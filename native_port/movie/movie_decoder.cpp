#include "native_port/movie/movie_decoder.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

#include "native_port/movie/usm_demuxer.h"
#include "native_port/movie/video_file.h"

#if defined(VALKYRIE_HAVE_FFMPEG)
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/frame.h>
#include <libavutil/mem.h>
}
#endif

namespace valkyrie::movie {

#if defined(VALKYRIE_HAVE_FFMPEG)

namespace {

// BT.601 limited-range YUV 4:2:0 to RGBA (MPEG-1 video).
inline std::uint8_t clamp8(int v) {
    return static_cast<std::uint8_t>(v < 0 ? 0 : (v > 255 ? 255 : v));
}

void yuv420_to_rgba(const AVFrame *f, int w, int h, std::uint8_t *dst) {
    for (int y = 0; y < h; ++y) {
        const std::uint8_t *py = f->data[0] + static_cast<std::ptrdiff_t>(y) * f->linesize[0];
        const std::uint8_t *pu = f->data[1] + static_cast<std::ptrdiff_t>(y / 2) * f->linesize[1];
        const std::uint8_t *pv = f->data[2] + static_cast<std::ptrdiff_t>(y / 2) * f->linesize[2];
        std::uint8_t *out = dst + static_cast<std::size_t>(y) * w * 4;
        for (int x = 0; x < w; ++x) {
            const int c = 298 * (py[x] - 16);
            const int d = pu[x / 2] - 128;
            const int e = pv[x / 2] - 128;
            out[0] = clamp8((c + 409 * e + 128) >> 8);
            out[1] = clamp8((c - 100 * d - 208 * e + 128) >> 8);
            out[2] = clamp8((c + 516 * d + 128) >> 8);
            out[3] = 255;
            out += 4;
        }
    }
}

// Feeds one payload, copied into a padded buffer as libavcodec requires.
int send_payload(AVCodecContext *ctx, AVPacket *pkt, const std::uint8_t *data, std::size_t size) {
    av_packet_unref(pkt);
    if (av_new_packet(pkt, static_cast<int>(size)) < 0) {
        return AVERROR(ENOMEM);
    }
    std::memcpy(pkt->data, data, size);
    return avcodec_send_packet(ctx, pkt);
}

}  // namespace

struct MovieDecoder::Impl {
    const std::uint8_t *data = nullptr;
    std::size_t size = 0;
    UsmStreams streams;
    AVCodecContext *video = nullptr;
    AVPacket *packet = nullptr;
    AVFrame *frame = nullptr;
    std::size_t next_packet = 0;
    bool flushed = false;
    bool ended = false;
    long current = -1;
    int width = 0;
    int height = 0;
    std::vector<std::uint8_t> rgba;

    ~Impl() {
        avcodec_free_context(&video);
        av_packet_free(&packet);
        av_frame_free(&frame);
    }

    // Produces the next display-order picture into `frame`. Returns false at end of stream or on error.
    bool next_picture() {
        for (;;) {
            const int r = avcodec_receive_frame(video, frame);
            if (r == 0) {
                return true;
            }
            if (r != AVERROR(EAGAIN)) {
                return false;  // AVERROR_EOF or a hard error
            }
            if (next_packet < streams.video.size()) {
                const UsmPacket &p = streams.video[next_packet++];
                const int s = send_payload(video, packet, data + p.offset, p.size);
                if (s < 0 && s != AVERROR_INVALIDDATA) {
                    return false;
                }
            } else if (!flushed) {
                flushed = true;
                avcodec_send_packet(video, nullptr);
            } else {
                return false;
            }
        }
    }

    bool step_to(long target) {
        bool got = false;
        while (current < target) {
            if (!next_picture()) {
                ended = true;
                break;
            }
            ++current;
            got = true;
        }
        if (got) {
            if (frame->format != AV_PIX_FMT_YUV420P || frame->width != width || frame->height != height) {
                std::fprintf(stderr, "[movie] unexpected picture format %d %dx%d\n", frame->format, frame->width,
                             frame->height);
                ended = true;
                return false;
            }
            rgba.resize(static_cast<std::size_t>(width) * height * 4);
            yuv420_to_rgba(frame, width, height, rgba.data());
        }
        return got;
    }
};

MovieDecoder::MovieDecoder() = default;
MovieDecoder::~MovieDecoder() = default;

bool MovieDecoder::available() {
    return true;
}

bool MovieDecoder::open(const std::uint8_t *data, std::size_t size) {
    file_.reset();
    impl_ = std::make_unique<Impl>();
    Impl &m = *impl_;
    m.data = data;
    m.size = size;
    if (!usm_demux(data, size, m.streams)) {
        std::fprintf(stderr, "[movie] not a USM movie (%zu bytes)\n", size);
        impl_.reset();
        return false;
    }
    const AVCodec *codec = avcodec_find_decoder(AV_CODEC_ID_MPEG1VIDEO);
    m.video = codec != nullptr ? avcodec_alloc_context3(codec) : nullptr;
    m.packet = av_packet_alloc();
    m.frame = av_frame_alloc();
    if (m.video == nullptr || m.packet == nullptr || m.frame == nullptr || avcodec_open2(m.video, codec, nullptr) < 0) {
        std::fprintf(stderr, "[movie] cannot open the mpeg1video decoder\n");
        impl_.reset();
        return false;
    }
    // Decode the first picture to learn the size.
    if (!m.next_picture()) {
        std::fprintf(stderr, "[movie] no decodable picture\n");
        impl_.reset();
        return false;
    }
    m.current = 0;
    m.width = m.frame->width;
    m.height = m.frame->height;
    if (m.width <= 0 || m.height <= 0 || m.frame->format != AV_PIX_FMT_YUV420P) {
        std::fprintf(stderr, "[movie] unsupported picture %dx%d fmt %d\n", m.width, m.height, m.frame->format);
        impl_.reset();
        return false;
    }
    m.rgba.resize(static_cast<std::size_t>(m.width) * m.height * 4);
    yuv420_to_rgba(m.frame, m.width, m.height, m.rgba.data());
    if (m.streams.fps <= 0.0) {
        m.streams.fps = 29.97;
    }
    return true;
}

int MovieDecoder::width() const { return file_ ? file_->width() : impl_ ? impl_->width : 0; }
int MovieDecoder::height() const { return file_ ? file_->height() : impl_ ? impl_->height : 0; }
double MovieDecoder::fps() const { return file_ ? file_->fps() : impl_ ? impl_->streams.fps : 0.0; }
std::size_t MovieDecoder::total_video_packets() const {
    return file_ ? static_cast<std::size_t>(file_->frame_count()) : impl_ ? impl_->streams.video.size() : 0;
}
const std::uint8_t *MovieDecoder::rgba() const {
    return file_ ? file_->rgba() : impl_ && impl_->current >= 0 ? impl_->rgba.data() : nullptr;
}
long MovieDecoder::current_frame() const { return file_ ? file_->current_frame() : impl_ ? impl_->current : -1; }
bool MovieDecoder::ended() const { return file_ ? file_->ended() : !impl_ || impl_->ended; }

bool MovieDecoder::advance_to(long frame_index) {
    if (file_) return file_->advance_to(frame_index);
    return impl_ && !impl_->ended && impl_->step_to(frame_index);
}

bool MovieDecoder::decode_audio(std::vector<std::int16_t> &pcm, int &sample_rate, int &channels) {
    pcm.clear();
    if (file_) return file_->decode_audio(pcm, sample_rate, channels);
    if (!impl_ || impl_->streams.audio.empty()) {
        return false;
    }
    const UsmStreams &s = impl_->streams;
    const std::uint8_t *first = impl_->data + s.audio.front().offset;
    const std::size_t first_size = s.audio.front().size;
    // ADX header: 0x80 0x00, u16 BE offset to the data (copyright string included), data starts at offset + 4.
    if (first_size < 4 || first[0] != 0x80 || first[1] != 0x00) {
        return false;
    }
    const std::size_t header_size = 4u + ((first[2] << 8) | first[3]);
    if (header_size > first_size) {
        return false;
    }
    const AVCodec *codec = avcodec_find_decoder(AV_CODEC_ID_ADPCM_ADX);
    AVCodecContext *ctx = codec != nullptr ? avcodec_alloc_context3(codec) : nullptr;
    if (ctx == nullptr) {
        return false;
    }
    ctx->extradata = static_cast<std::uint8_t *>(av_mallocz(header_size + AV_INPUT_BUFFER_PADDING_SIZE));
    std::memcpy(ctx->extradata, first, header_size);
    ctx->extradata_size = static_cast<int>(header_size);
    AVPacket *pkt = av_packet_alloc();
    AVFrame *frm = av_frame_alloc();
    bool ok = pkt != nullptr && frm != nullptr && avcodec_open2(ctx, codec, nullptr) >= 0;
    sample_rate = ok ? ctx->sample_rate : 0;
    channels = ok ? ctx->ch_layout.nb_channels : 0;
    ok = ok && sample_rate > 0 && channels > 0 && ctx->sample_fmt == AV_SAMPLE_FMT_S16P;

    auto drain = [&]() {
        while (avcodec_receive_frame(ctx, frm) == 0) {
            const std::size_t base = pcm.size();
            pcm.resize(base + static_cast<std::size_t>(frm->nb_samples) * channels);
            for (int i = 0; i < frm->nb_samples; ++i) {
                for (int c = 0; c < channels; ++c) {
                    pcm[base + static_cast<std::size_t>(i) * channels + c] =
                        reinterpret_cast<const std::int16_t *>(frm->extended_data[c])[i];
                }
            }
        }
    };
    // The decoder wants whole 18-byte-per-channel blocks; USM chunks are not guaranteed to be block aligned, so
    // the stream is re-cut into block-aligned packets.
    const std::size_t block = static_cast<std::size_t>(18) * (channels > 0 ? channels : 1);
    std::vector<std::uint8_t> carry;
    for (std::size_t i = 0; ok && i < s.audio.size(); ++i) {
        const UsmPacket &p = s.audio[i];
        const std::uint8_t *d = impl_->data + p.offset;
        std::size_t n = p.size;
        if (i == 0) {
            d += header_size;
            n -= header_size;
        }
        carry.insert(carry.end(), d, d + n);
        const std::size_t usable = carry.size() / block * block;
        if (usable == 0) {
            continue;
        }
        if (send_payload(ctx, pkt, carry.data(), usable) < 0) {
            break;  // end marker or damaged tail: keep what decoded
        }
        drain();
        carry.erase(carry.begin(), carry.begin() + static_cast<std::ptrdiff_t>(usable));
    }
    if (ok) {
        avcodec_send_packet(ctx, nullptr);
        drain();
    }
    av_frame_free(&frm);
    av_packet_free(&pkt);
    avcodec_free_context(&ctx);
    return ok && !pcm.empty();
}

bool MovieDecoder::open_file(const std::string &path) {
    auto file = std::make_unique<VideoFile>();
    if (!file->open(path)) return false;
    impl_.reset();
    file_ = std::move(file);
    return true;
}

#else  // !VALKYRIE_HAVE_FFMPEG

struct MovieDecoder::Impl {};
MovieDecoder::MovieDecoder() = default;
MovieDecoder::~MovieDecoder() = default;
bool MovieDecoder::open_file(const std::string &) { return false; }
bool MovieDecoder::available() { return false; }
bool MovieDecoder::open(const std::uint8_t *, std::size_t) {
    std::fprintf(stderr, "[movie] built without FFmpeg: movies are skipped\n");
    return false;
}
int MovieDecoder::width() const { return 0; }
int MovieDecoder::height() const { return 0; }
double MovieDecoder::fps() const { return 0.0; }
std::size_t MovieDecoder::total_video_packets() const { return 0; }
bool MovieDecoder::advance_to(long) { return false; }
const std::uint8_t *MovieDecoder::rgba() const { return nullptr; }
long MovieDecoder::current_frame() const { return -1; }
bool MovieDecoder::ended() const { return true; }
bool MovieDecoder::decode_audio(std::vector<std::int16_t> &, int &, int &) { return false; }

#endif

}  // namespace valkyrie::movie
