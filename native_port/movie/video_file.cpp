#include "native_port/movie/video_file.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#if defined(VALKYRIE_HAVE_FFMPEG_VIDEO)
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/channel_layout.h>
#include <libswresample/swresample.h>
#include <libswscale/swscale.h>
}
#endif

namespace valkyrie::movie {

#if defined(VALKYRIE_HAVE_FFMPEG_VIDEO)

namespace {

constexpr int kMaxSide = 4096;                // larger pictures are scaled down (texture size limit)
constexpr int kAudioRate = 48000;
constexpr std::size_t kMaxAudioFrames = static_cast<std::size_t>(kAudioRate) * 60 * 30;

// One stream of a file and its decoder.
struct Stream {
    AVFormatContext *format = nullptr;
    AVCodecContext *codec = nullptr;
    AVPacket *packet = nullptr;
    int index = -1;
    bool draining = false;

    ~Stream() {
        av_packet_free(&packet);
        avcodec_free_context(&codec);
        avformat_close_input(&format);
    }

    bool open(const std::string &path, AVMediaType type) {
        if (avformat_open_input(&format, path.c_str(), nullptr, nullptr) < 0 ||
            avformat_find_stream_info(format, nullptr) < 0) {
            return false;
        }
        const AVCodec *decoder = nullptr;
        index = av_find_best_stream(format, type, -1, -1, &decoder, 0);
        if (index < 0 || decoder == nullptr) {
            return false;
        }
        for (unsigned i = 0; i < format->nb_streams; ++i) {
            if (static_cast<int>(i) != index) format->streams[i]->discard = AVDISCARD_ALL;
        }
        codec = avcodec_alloc_context3(decoder);
        packet = av_packet_alloc();
        if (codec == nullptr || packet == nullptr ||
            avcodec_parameters_to_context(codec, format->streams[index]->codecpar) < 0) {
            return false;
        }
        codec->pkt_timebase = format->streams[index]->time_base;
        codec->thread_count = 0;  // as many as the machine has
        return avcodec_open2(codec, decoder, nullptr) >= 0;
    }

    // The next decoded frame; false at the end of the stream or on a hard error.
    bool next(AVFrame *frame) {
        for (;;) {
            const int r = avcodec_receive_frame(codec, frame);
            if (r == 0) return true;
            if (r != AVERROR(EAGAIN)) return false;
            if (draining) return false;
            if (av_read_frame(format, packet) < 0) {
                draining = true;
                avcodec_send_packet(codec, nullptr);
                continue;
            }
            if (packet->stream_index == index) {
                const int s = avcodec_send_packet(codec, packet);
                if (s < 0 && s != AVERROR_INVALIDDATA) {
                    av_packet_unref(packet);
                    return false;
                }
            }
            av_packet_unref(packet);
        }
    }

    // A frame's time in seconds from the start of the file, or `fallback` when it has none.
    double seconds(const AVFrame *frame, double fallback) const {
        if (frame->best_effort_timestamp == AV_NOPTS_VALUE) return fallback;
        const double t = frame->best_effort_timestamp * av_q2d(format->streams[index]->time_base);
        const double start = format->start_time == AV_NOPTS_VALUE ? 0.0 : format->start_time / double(AV_TIME_BASE);
        return t - start;
    }
};

}  // namespace

struct VideoFile::Impl {
    std::string path;
    Stream video;
    SwsContext *scale = nullptr;
    AVFrame *shown = nullptr;    // the current picture
    AVFrame *pending = nullptr;  // the one after it
    bool has_pending = false;
    double shown_time = 0.0;
    double pending_time = 0.0;
    double fps = 30.0;
    int width = 0;
    int height = 0;
    long current = -1;
    bool ended = false;
    std::vector<std::uint8_t> rgba;

    ~Impl() {
        sws_freeContext(scale);
        av_frame_free(&shown);
        av_frame_free(&pending);
    }

    void read_pending() {
        has_pending = video.next(pending);
        if (has_pending) pending_time = video.seconds(pending, shown_time + 1.0 / fps);
    }

    bool convert() {
        scale = sws_getCachedContext(scale, shown->width, shown->height, static_cast<AVPixelFormat>(shown->format), width,
                                     height, AV_PIX_FMT_RGBA, SWS_BILINEAR, nullptr, nullptr, nullptr);
        if (scale == nullptr) return false;
        // The file's colour matrix; untagged HD video is BT.709, smaller BT.601.
        int space = shown->colorspace;
        if (space == AVCOL_SPC_UNSPECIFIED) space = shown->height >= 720 ? SWS_CS_ITU709 : SWS_CS_ITU601;
        const int full = shown->color_range == AVCOL_RANGE_JPEG ? 1 : 0;
        sws_setColorspaceDetails(scale, sws_getCoefficients(space), full, sws_getCoefficients(SWS_CS_DEFAULT), 1, 0,
                                 1 << 16, 1 << 16);
        std::uint8_t *dst[4] = {rgba.data(), nullptr, nullptr, nullptr};
        const int stride[4] = {width * 4, 0, 0, 0};
        return sws_scale(scale, shown->data, shown->linesize, 0, shown->height, dst, stride) > 0;
    }

    // Makes the pending picture current and reads the one after it.
    void step() {
        std::swap(shown, pending);
        shown_time = pending_time;
        read_pending();
    }
};

VideoFile::VideoFile() = default;
VideoFile::~VideoFile() = default;

bool VideoFile::open(const std::string &path) {
    impl_ = std::make_unique<Impl>();
    Impl &m = *impl_;
    m.path = path;
    m.shown = av_frame_alloc();
    m.pending = av_frame_alloc();
    if (m.shown == nullptr || m.pending == nullptr || !m.video.open(path, AVMEDIA_TYPE_VIDEO)) {
        impl_.reset();
        return false;
    }
    const AVStream *stream = m.video.format->streams[m.video.index];
    const AVRational rate = stream->avg_frame_rate.num > 0 ? stream->avg_frame_rate : stream->r_frame_rate;
    if (rate.num > 0 && rate.den > 0) m.fps = av_q2d(rate);
    m.read_pending();
    if (!m.has_pending || m.pending->width <= 0 || m.pending->height <= 0) {
        impl_.reset();
        return false;
    }
    const double fit = std::min(1.0, double(kMaxSide) / std::max(m.pending->width, m.pending->height));
    m.width = std::max(1, static_cast<int>(m.pending->width * fit));
    m.height = std::max(1, static_cast<int>(m.pending->height * fit));
    m.rgba.resize(static_cast<std::size_t>(m.width) * m.height * 4);
    m.step();
    m.current = 0;
    if (!m.convert()) {
        impl_.reset();
        return false;
    }
    return true;
}

int VideoFile::width() const { return impl_ ? impl_->width : 0; }
int VideoFile::height() const { return impl_ ? impl_->height : 0; }
double VideoFile::fps() const { return impl_ ? impl_->fps : 0.0; }
long VideoFile::frame_count() const {
    if (!impl_ || impl_->video.format->duration <= 0) return 0;
    return std::lround(impl_->video.format->duration / double(AV_TIME_BASE) * impl_->fps);
}
const std::uint8_t *VideoFile::rgba() const { return impl_ ? impl_->rgba.data() : nullptr; }
long VideoFile::current_frame() const { return impl_ ? impl_->current : -1; }
bool VideoFile::ended() const { return !impl_ || impl_->ended; }

bool VideoFile::advance_to(long frame_index) {
    if (!impl_ || impl_->ended || frame_index <= impl_->current) return false;
    Impl &m = *impl_;
    const double now = frame_index / m.fps;
    bool changed = false;
    while (m.has_pending && m.pending_time <= now + 0.5 / m.fps) {
        m.step();
        changed = true;
    }
    if (!m.has_pending && now >= m.shown_time + 1.0 / m.fps) {
        m.ended = true;  // the last picture has had its time
    }
    m.current = frame_index;
    if (changed && !m.convert()) {
        m.ended = true;
        return false;
    }
    return changed;
}

bool VideoFile::decode_audio(std::vector<std::int16_t> &pcm, int &sample_rate, int &channels) const {
    pcm.clear();
    sample_rate = kAudioRate;
    channels = 2;
    if (!impl_) return false;
    Stream audio;
    if (!audio.open(impl_->path, AVMEDIA_TYPE_AUDIO)) return false;
    AVFrame *frame = av_frame_alloc();
    SwrContext *resample = nullptr;
    const AVChannelLayout stereo = AV_CHANNEL_LAYOUT_STEREO;
    bool first = true;
    bool ok = frame != nullptr;
    auto convert = [&](const std::uint8_t **in, int samples) {
        const int room = swr_get_out_samples(resample, samples);
        if (room <= 0) return;
        const std::size_t base = pcm.size();
        pcm.resize(base + static_cast<std::size_t>(room) * 2);
        std::uint8_t *out = reinterpret_cast<std::uint8_t *>(pcm.data() + base);
        const int got = swr_convert(resample, &out, room, in, samples);
        pcm.resize(base + static_cast<std::size_t>(std::max(got, 0)) * 2);
    };
    while (ok && pcm.size() / 2 < kMaxAudioFrames && audio.next(frame)) {
        if (resample == nullptr) {
            ok = swr_alloc_set_opts2(&resample, &stereo, AV_SAMPLE_FMT_S16, kAudioRate, &frame->ch_layout,
                                     static_cast<AVSampleFormat>(frame->format), frame->sample_rate, 0, nullptr) >= 0 &&
                 swr_init(resample) >= 0;
            if (!ok) break;
        }
        if (first) {  // a track that starts later than the pictures is led in with silence
            first = false;
            const double start = std::min(audio.seconds(frame, 0.0), 60.0);
            if (start > 0.0) pcm.resize(static_cast<std::size_t>(start * kAudioRate) * 2, 0);
        }
        convert(const_cast<const std::uint8_t **>(frame->extended_data), frame->nb_samples);
    }
    if (ok && resample != nullptr) convert(nullptr, 0);
    swr_free(&resample);
    av_frame_free(&frame);
    return ok && !pcm.empty();
}

#else  // !VALKYRIE_HAVE_FFMPEG_VIDEO

struct VideoFile::Impl {};
VideoFile::VideoFile() = default;
VideoFile::~VideoFile() = default;
bool VideoFile::open(const std::string &) {
    std::fprintf(stderr, "[movie] built without FFmpeg video support: custom videos are not played\n");
    return false;
}
int VideoFile::width() const { return 0; }
int VideoFile::height() const { return 0; }
double VideoFile::fps() const { return 0.0; }
long VideoFile::frame_count() const { return 0; }
bool VideoFile::advance_to(long) { return false; }
const std::uint8_t *VideoFile::rgba() const { return nullptr; }
long VideoFile::current_frame() const { return -1; }
bool VideoFile::ended() const { return true; }
bool VideoFile::decode_audio(std::vector<std::int16_t> &, int &, int &) const { return false; }

#endif

}  // namespace valkyrie::movie
