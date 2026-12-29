#include "native_port/movie/video_import.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <memory>

#include "native_port/lift/cpk_archive.h"
#include "native_port/movie/movie_decoder.h"
#include "native_port/movie/usm_demuxer.h"
#include "native_port/ps1/vp_disc.h"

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

namespace fs = std::filesystem;

struct Sound {
    std::vector<std::int16_t> pcm;  // interleaved
    int rate = 0, channels = 0;
    std::size_t frames() const { return channels > 0 ? pcm.size() / static_cast<std::size_t>(channels) : 0; }
};

// An MP4 file of MPEG-4 Part 2 pictures and AAC sound (FFmpeg's own encoders, which every build has and common players
// read), written to <path>.part and renamed when complete.
class Mp4Writer {
public:
    ~Mp4Writer() {
        avcodec_free_context(&video_);
        avcodec_free_context(&audio_);
        av_frame_free(&samples_);
        av_packet_free(&packet_);
        if (format_ != nullptr) {
            avio_closep(&format_->pb);
            avformat_free_context(format_);
        }
        if (!done_ && !part_.empty()) {
            std::error_code ec;
            fs::remove(fs::u8path(part_), ec);
        }
    }

    // `sound` (may be empty) must outlive the writer; pictures are limited-range YUV 4:2:0.
    bool open(const std::string &path, int width, int height, AVRational frame_rate, const Sound &sound) {
        path_ = path;
        part_ = path + ".part";
        sound_ = &sound;
        packet_ = av_packet_alloc();
        if (packet_ == nullptr || avformat_alloc_output_context2(&format_, nullptr, "mp4", nullptr) < 0) return false;
        const AVCodec *codec = avcodec_find_encoder(AV_CODEC_ID_MPEG4);
        if (codec == nullptr || (video_ = avcodec_alloc_context3(codec)) == nullptr) return false;
        video_->width = width;
        video_->height = height;
        video_->pix_fmt = AV_PIX_FMT_YUV420P;
        video_->color_range = AVCOL_RANGE_MPEG;
        video_->time_base = av_inv_q(frame_rate);
        video_->framerate = frame_rate;
        video_->gop_size = 30;
        video_->max_b_frames = 0;
        video_->flags |= AV_CODEC_FLAG_QSCALE | AV_CODEC_FLAG_GLOBAL_HEADER;
        video_->global_quality = 2 * FF_QP2LAMBDA;  // a fixed, high quality
        if (avcodec_open2(video_, codec, nullptr) < 0 || !add_stream(video_)) return false;
        if (!sound.pcm.empty()) {
            const AVCodec *aac = avcodec_find_encoder(AV_CODEC_ID_AAC);
            if (aac == nullptr || (audio_ = avcodec_alloc_context3(aac)) == nullptr) return false;
            audio_->sample_fmt = AV_SAMPLE_FMT_FLTP;
            audio_->sample_rate = sound.rate;
            av_channel_layout_default(&audio_->ch_layout, sound.channels);
            audio_->bit_rate = 96000 * sound.channels;
            audio_->time_base = AVRational{1, sound.rate};
            audio_->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
            if (avcodec_open2(audio_, aac, nullptr) < 0 || !add_stream(audio_)) return false;
            samples_ = av_frame_alloc();
            if (samples_ == nullptr) return false;
            samples_->format = AV_SAMPLE_FMT_FLTP;
            samples_->sample_rate = sound.rate;
            samples_->nb_samples = audio_->frame_size;
            if (av_channel_layout_copy(&samples_->ch_layout, &audio_->ch_layout) < 0 || av_frame_get_buffer(samples_, 0) < 0)
                return false;
        }
        return avio_open(&format_->pb, part_.c_str(), AVIO_FLAG_WRITE) >= 0 && avformat_write_header(format_, nullptr) >= 0;
    }

    // The next picture, in display order.
    bool picture(AVFrame *frame) {
        if (!sound_until(av_q2d(video_->time_base) * static_cast<double>(pictures_))) return false;
        frame->pts = pictures_++;
        frame->pict_type = AV_PICTURE_TYPE_NONE;  // the decoder's picture types are not this encoder's to follow
        frame->quality = video_->global_quality;
        return encode(video_, 0, frame);
    }

    bool finish() {
        if (!sound_until(1e9) || !encode(video_, 0, nullptr) || (audio_ != nullptr && !encode(audio_, 1, nullptr)) ||
            av_write_trailer(format_) < 0 || avio_closep(&format_->pb) < 0)
            return false;
        std::error_code ec;
        fs::rename(fs::u8path(part_), fs::u8path(path_), ec);
        done_ = !ec;
        return done_;
    }

private:
    bool add_stream(const AVCodecContext *codec) {
        AVStream *stream = avformat_new_stream(format_, nullptr);
        if (stream == nullptr || avcodec_parameters_from_context(stream->codecpar, codec) < 0) return false;
        stream->time_base = codec->time_base;
        return true;
    }

    // Sends a frame (null: the end) and writes what the encoder gives back.
    bool encode(AVCodecContext *codec, int stream, const AVFrame *frame) {
        if (avcodec_send_frame(codec, frame) < 0) return false;
        for (;;) {
            const int r = avcodec_receive_packet(codec, packet_);
            if (r == AVERROR(EAGAIN) || r == AVERROR_EOF) return true;
            if (r < 0) return false;
            packet_->stream_index = stream;
            if (stream == 0) packet_->duration = 1;
            av_packet_rescale_ts(packet_, codec->time_base, format_->streams[stream]->time_base);
            if (av_interleaved_write_frame(format_, packet_) < 0) return false;
        }
    }

    bool sound_until(double seconds) {
        if (audio_ == nullptr) return true;
        const std::size_t total = sound_->frames(), channels = static_cast<std::size_t>(sound_->channels);
        while (sound_pos_ < total && static_cast<double>(sound_pos_) / sound_->rate <= seconds) {
            const std::size_t n = std::min<std::size_t>(audio_->frame_size, total - sound_pos_);
            if (av_frame_make_writable(samples_) < 0) return false;
            samples_->nb_samples = static_cast<int>(n);  // only the last one is shorter
            for (std::size_t c = 0; c < channels; ++c) {
                float *out = reinterpret_cast<float *>(samples_->extended_data[c]);
                for (std::size_t i = 0; i < n; ++i) out[i] = sound_->pcm[(sound_pos_ + i) * channels + c] / 32768.0f;
            }
            samples_->pts = static_cast<std::int64_t>(sound_pos_);
            if (!encode(audio_, 1, samples_)) return false;
            sound_pos_ += n;
        }
        return true;
    }

    AVFormatContext *format_ = nullptr;
    AVCodecContext *video_ = nullptr, *audio_ = nullptr;
    AVFrame *samples_ = nullptr;
    AVPacket *packet_ = nullptr;
    const Sound *sound_ = nullptr;
    std::size_t sound_pos_ = 0;
    std::int64_t pictures_ = 0;
    std::string path_, part_;
    bool done_ = false;
};

// A video decoder whose pictures go to an Mp4Writer.
struct Decoder {
    AVCodecContext *context = nullptr;
    AVFrame *frame = av_frame_alloc();
    AVPacket *packet = av_packet_alloc();
    ~Decoder() {
        avcodec_free_context(&context);
        av_frame_free(&frame);
        av_packet_free(&packet);
    }

    bool open(AVCodecID id, int width, int height) {
        const AVCodec *codec = avcodec_find_decoder(id);
        if (codec == nullptr || (context = avcodec_alloc_context3(codec)) == nullptr) return false;
        context->width = width;
        context->height = height;
        return frame != nullptr && packet != nullptr && avcodec_open2(context, codec, nullptr) >= 0;
    }

    // Decodes one coded picture (size 0: the end) and writes whatever comes out.
    bool decode(const std::uint8_t *data, std::size_t size, Mp4Writer &out) {
        if (size > 0) {
            if (av_new_packet(packet, static_cast<int>(size)) < 0) return false;
            std::memcpy(packet->data, data, size);
        }
        const int sent = avcodec_send_packet(context, size > 0 ? packet : nullptr);
        av_packet_unref(packet);
        if (sent < 0 && sent != AVERROR_INVALIDDATA) return false;
        while (avcodec_receive_frame(context, frame) == 0)
            if (!out.picture(frame)) return false;
        return true;
    }
};

// ---- Android ------------------------------------------------------------------------------------------------------

// A USM movie (MPEG-1 pictures, ADX sound) as MP4.
bool write_android(const std::vector<unsigned char> &data, const std::string &path) {
    UsmStreams streams;
    MovieDecoder movie;
    if (!usm_demux(data.data(), data.size(), streams) || !movie.open(data.data(), data.size())) return false;
    Sound sound;
    if (!movie.decode_audio(sound.pcm, sound.rate, sound.channels)) sound = Sound{};
    Decoder decoder;
    Mp4Writer out;
    if (!decoder.open(AV_CODEC_ID_MPEG1VIDEO, movie.width(), movie.height()) ||
        !out.open(path, movie.width(), movie.height(), av_d2q(streams.fps > 0 ? streams.fps : 30000.0 / 1001, 60000), sound))
        return false;
    for (const UsmPacket &p : streams.video)
        if (p.size > 0 && !decoder.decode(data.data() + p.offset, p.size, out)) return false;
    return decoder.decode(nullptr, 0, out) && out.finish();
}

// ---- PlayStation --------------------------------------------------------------------------------------------------

// One movie: VALKYRIE.BIN file numbers (the Japanese disc numbers them differently) and its sound.
struct Ps1Movie {
    const char *name;
    int disc;            // the disc that has it
    int us_file, jp_file;
};
constexpr Ps1Movie kOpening = {"opening", 1, 8, 8};
constexpr Ps1Movie kFinal = {"final", 2, 4864, 4981};
// The ending's voice lines, started by its field script at these movie frames (15 per second).
constexpr struct {
    int us_file, jp_file, frame;
} kFinalVoices[] = {{0x12fc, 0x12fc + 117, 45}, {0x12fd, 0x12fd + 117, 190}, {0x12fe, 0x12fe + 117, 386},
                    {0x12ff, 0x12ff + 117, 457}};
constexpr int kPs1Fps = 15;
constexpr char kAndroidOpening[] = "s00_all";

std::uint32_t le32(const std::uint8_t *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (std::uint32_t(p[3]) << 24);
}

// The frames of an STR movie file (2048-byte sectors with a 32-byte header each), as MDEC bitstreams.
bool str_frames(const std::vector<unsigned char> &file, std::vector<std::vector<unsigned char>> *frames, int *width,
                int *height) {
    std::uint32_t number = 0;
    for (std::size_t s = 0; s + 2048 <= file.size(); s += 2048) {
        const std::uint8_t *h = file.data() + s;
        if (h[0] != 0x60 || h[1] != 0x01 || h[2] != 0x01 || h[3] != 0x80) continue;
        const unsigned chunk = h[4] | (h[5] << 8), chunks = h[6] | (h[7] << 8);
        if (chunk >= chunks || chunks > 64) continue;
        if (chunk == 0) {
            number = le32(h + 8);
            frames->emplace_back(static_cast<std::size_t>(chunks) * 2016);
            *width = h[16] | (h[17] << 8);
            *height = h[18] | (h[19] << 8);
        }
        if (frames->empty() || le32(h + 8) != number || (chunk + 1) * 2016u > frames->back().size()) continue;
        std::memcpy(frames->back().data() + chunk * 2016, h + 32, 2016);
    }
    return !frames->empty() && *width > 0 && *width <= 640 && *height > 0 && *height <= 512;
}

// A voice file: a one-tone sequence, then at `tone` the tone record and its SPU ADPCM stream.
bool voice(ps1::VpDisc &disc, int number, std::vector<std::int16_t> *out, int *rate) {
    std::vector<unsigned char> f;
    if (!disc.file(number, &f) || f.size() < 0x40 || le32(f.data() + 4) != 0x80000004u) return false;
    const std::size_t tone = le32(f.data());
    if (tone + 0x22 > f.size()) return false;
    const std::size_t start = tone + (f[tone + 4] | (f[tone + 5] << 8)), size = le32(f.data() + tone + 0x1c);
    const int note = f[tone + 0x21];
    *rate = note == 0xf4 ? 22642 : note == 0xee ? 15999 : note == 0xe8 ? 11315 : 0;
    if (*rate == 0 || start + size > f.size()) return false;
    static constexpr int kFilter[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};
    int s1 = 0, s2 = 0;
    out->clear();
    for (std::size_t o = start; o + 16 <= start + size; o += 16) {
        const int shift = f[o] & 15, filter = std::min(f[o] >> 4, 4);
        for (int i = 0; i < 28; ++i) {
            const int nibble = (f[o + 2 + i / 2] >> ((i & 1) * 4)) & 15;
            int v = static_cast<std::int16_t>(nibble << 12) >> (shift <= 12 ? shift : 9);
            v += (s1 * kFilter[filter][0] + s2 * kFilter[filter][1] + 32) >> 6;
            v = std::clamp(v, -32768, 32767);
            out->push_back(static_cast<std::int16_t>(v));
            s2 = s1;
            s1 = v;
        }
        if (f[o + 1] & 1) break;
    }
    return !out->empty();
}

// The opening has no sound of its own on the disc that is known: the Android opening's, cut to length and faded out.
bool opening_sound(const cpk::Archive &movies, double seconds, Sound *sound) {
    for (std::uint32_t id = 0; id < 512; ++id) {
        const cpk::Entry *e = movies.find_by_id(id);
        if (e == nullptr) continue;
        const std::vector<unsigned char> data = movies.read(*e);
        if (usm_movie_name(data.data(), data.size()) != kAndroidOpening) continue;
        MovieDecoder decoder;
        if (!decoder.open(data.data(), data.size()) || !decoder.decode_audio(sound->pcm, sound->rate, sound->channels))
            return false;
        const std::size_t frames = std::min(sound->frames(), static_cast<std::size_t>(seconds * sound->rate));
        const std::size_t fade = std::min(frames, static_cast<std::size_t>(1.5 * sound->rate));
        sound->pcm.resize(frames * sound->channels);
        for (std::size_t i = 0; i < fade * sound->channels; ++i) {
            std::int16_t &v = sound->pcm[sound->pcm.size() - 1 - i];
            v = static_cast<std::int16_t>(v * static_cast<double>(i / sound->channels) / static_cast<double>(fade));
        }
        return true;
    }
    return false;
}

// The voices' rates (22642 Hz and the like) are not ones AAC stores: resampled to 44100.
bool to_aac_rate(Sound *sound) {
    constexpr int kRate = 44100;
    SwrContext *swr = nullptr;
    AVChannelLayout layout;
    av_channel_layout_default(&layout, sound->channels);
    if (swr_alloc_set_opts2(&swr, &layout, AV_SAMPLE_FMT_S16, kRate, &layout, AV_SAMPLE_FMT_S16, sound->rate, 0, nullptr) < 0 ||
        swr_init(swr) < 0) {
        swr_free(&swr);
        return false;
    }
    const int in = static_cast<int>(sound->frames()), room = swr_get_out_samples(swr, in);
    std::vector<std::int16_t> pcm(static_cast<std::size_t>(std::max(room, 0)) * sound->channels);
    std::uint8_t *out = reinterpret_cast<std::uint8_t *>(pcm.data());
    const std::uint8_t *from = reinterpret_cast<const std::uint8_t *>(sound->pcm.data());
    int got = swr_convert(swr, &out, room, &from, in);
    if (got >= 0) {
        std::uint8_t *rest = reinterpret_cast<std::uint8_t *>(pcm.data() + static_cast<std::size_t>(got) * sound->channels);
        got += std::max(swr_convert(swr, &rest, room - got, nullptr, 0), 0);
    }
    swr_free(&swr);
    if (got <= 0) return false;
    pcm.resize(static_cast<std::size_t>(got) * sound->channels);
    sound->pcm = std::move(pcm);
    sound->rate = kRate;
    return true;
}

bool final_sound(ps1::VpDisc &disc, bool japanese, double seconds, Sound *sound) {
    for (const auto &line : kFinalVoices) {
        std::vector<std::int16_t> pcm;
        int rate = 0;
        if (!voice(disc, japanese ? line.jp_file : line.us_file, &pcm, &rate) || (sound->rate != 0 && rate != sound->rate))
            return false;
        if (sound->rate == 0) {
            sound->rate = rate;
            sound->channels = 1;
            sound->pcm.assign(static_cast<std::size_t>(seconds * rate), 0);
        }
        const std::size_t at = static_cast<std::size_t>(line.frame) * rate / kPs1Fps;
        for (std::size_t i = 0; i < pcm.size() && at + i < sound->pcm.size(); ++i)
            sound->pcm[at + i] = static_cast<std::int16_t>(std::clamp(sound->pcm[at + i] + pcm[i], -32768, 32767));
    }
    return to_aac_rate(sound);
}

// Decodes the MDEC frames into an MP4: the picture as it is on the disc (4:3); playback keeps that shape
// (lift/xp_movie_port.cpp).
bool write_ps1(const std::vector<std::vector<unsigned char>> &frames, int width, int height, const Sound &sound,
               const std::string &path, const std::function<void(double)> &progress) {
    Decoder decoder;
    Mp4Writer out;
    if (!decoder.open(AV_CODEC_ID_MDEC, width, height) ||
        !out.open(path, width, height, AVRational{kPs1Fps, 1}, sound))
        return false;
    // To limited-range 4:2:0 from whatever the decoder gives, as the game's other movies are.
    struct Converter {
        SwsContext *scale = nullptr;
        AVFrame *frame = av_frame_alloc();
        ~Converter() {
            sws_freeContext(scale);
            av_frame_free(&frame);
        }
    } c;
    c.frame->format = AV_PIX_FMT_YUV420P;
    c.frame->width = width;
    c.frame->height = height;
    if (av_frame_get_buffer(c.frame, 0) < 0) return false;
    std::size_t index = 0;
    for (const std::vector<unsigned char> &f : frames) {
        if (av_new_packet(decoder.packet, static_cast<int>(f.size())) < 0) return false;
        std::memcpy(decoder.packet->data, f.data(), f.size());
        const int sent = avcodec_send_packet(decoder.context, decoder.packet);
        av_packet_unref(decoder.packet);
        if (sent < 0 || avcodec_receive_frame(decoder.context, decoder.frame) < 0) return false;
        if (c.scale == nullptr) {
            c.scale = sws_getContext(width, height, static_cast<AVPixelFormat>(decoder.frame->format), width, height,
                                     AV_PIX_FMT_YUV420P, SWS_POINT | SWS_ACCURATE_RND, nullptr, nullptr, nullptr);
            if (c.scale == nullptr) return false;
        }
        if (av_frame_make_writable(c.frame) < 0) return false;
        sws_scale(c.scale, decoder.frame->data, decoder.frame->linesize, 0, height, c.frame->data, c.frame->linesize);
        if (!out.picture(c.frame)) return false;
        if (++index % 100 == 0) progress(static_cast<double>(index) / static_cast<double>(frames.size()));
    }
    return out.finish();
}

// <folder>/<name>.<a video extension> is there.
bool have_video(const std::string &folder, const std::string &name) {
    for (const char *ext : {"mp4", "m4v", "mov", "mkv", "webm", "MP4", "M4V", "MOV", "MKV", "WEBM"}) {
        std::error_code ec;
        if (fs::exists(fs::u8path(folder + "/" + name + "." + ext), ec)) return true;
    }
    return false;
}

}  // namespace

bool import_videos(const VideoImportOptions &o, const std::function<void(double, const std::string &)> &progress,
                   std::vector<std::string> *summary) {
    std::error_code ec;
    fs::create_directories(fs::u8path(o.folder + (o.ps1 ? "/ps1" : "")), ec);
    if (ec) {
        summary->push_back("cannot create " + o.folder + ": " + ec.message());
        return false;
    }
    bool ok = true;
    cpk::Archive movies;
    const bool have_movies = movies.open(o.movie_cpk);
    if (o.android) {
        if (!have_movies) {
            summary->push_back("cannot open " + o.movie_cpk + ": import the game data first");
            return false;
        }
        int written = 0, kept = 0, failed = 0;
        std::size_t seen = 0;
        for (std::uint32_t id = 0; id < 4096 && seen < movies.file_count(); ++id) {
            const cpk::Entry *e = movies.find_by_id(id);
            if (e == nullptr) continue;
            ++seen;
            const std::vector<unsigned char> data = movies.read(*e);
            const std::string name = usm_movie_name(data.data(), data.size());
            if (name.empty()) continue;
            progress(static_cast<double>(seen) / static_cast<double>(movies.file_count()), name);
            // An existing video of the player's own, in any format, is never replaced.
            if (have_video(o.folder, name) && !o.overwrite) ++kept;
            else if (write_android(data, o.folder + "/" + name + ".mp4")) ++written;
            else ++failed;
        }
        summary->push_back("Android videos: " + std::to_string(written) + " written, " + std::to_string(kept) +
                           " already there" + (failed ? ", " + std::to_string(failed) + " failed" : ""));
        ok = ok && failed == 0 && written + kept > 0;
    }
    if (o.ps1) {
        int wanted = 0, done = 0;
        std::string problem;  // the first video that failed, and why: repeated in the closing line
        for (const bool japanese : {false, true}) {
            const std::vector<std::string> &images = japanese ? o.jp_discs : o.us_discs;
            if (images.empty()) continue;
            for (const Ps1Movie &m : {kOpening, kFinal}) {
                const std::string name = std::string(m.name) + (japanese ? "-jp" : "-us");
                const std::string label = std::string(japanese ? "Japanese " : "US ") + m.name;
                const std::string path = o.folder + "/ps1/" + name + ".mp4";
                ++wanted;
                if (fs::exists(fs::u8path(path), ec) && !o.overwrite) {
                    summary->push_back(label + ": already there");
                    ++done;
                    continue;
                }
                ps1::VpDisc disc;
                bool found = false;
                for (const std::string &image : images)
                    if (disc.open(image) && disc.disc_number() == m.disc) {
                        found = true;
                        break;
                    }
                if (!found) {
                    summary->push_back(label + ": needs disc " + std::to_string(m.disc));
                    if (problem.empty()) problem = summary->back();
                    continue;
                }
                progress(0, label);
                std::vector<unsigned char> file;
                std::vector<std::vector<unsigned char>> frames;
                int width = 0, height = 0;
                if (!disc.file(japanese ? m.jp_file : m.us_file, &file) || !str_frames(file, &frames, &width, &height)) {
                    summary->push_back(label + ": not found on the disc");
                    if (problem.empty()) problem = summary->back();
                    continue;
                }
                const double seconds = static_cast<double>(frames.size()) / kPs1Fps;
                Sound sound;
                const bool sounded = m.disc == 1 ? have_movies && opening_sound(movies, seconds, &sound)
                                                 : final_sound(disc, japanese, seconds, &sound);
                if (!sounded) sound = Sound{};
                if (!write_ps1(frames, width, height, sound, path, [&](double f) { progress(f, label); })) {
                    summary->push_back(label + ": could not be written");
                    if (problem.empty()) problem = summary->back();
                    continue;
                }
                ++done;
                summary->push_back(label + (sounded ? ": written" : ": written without sound"));
            }
        }
        summary->push_back("PlayStation videos: " + std::to_string(done) + " of " + std::to_string(wanted) + " ready" +
                           (problem.empty() ? "" : " (" + problem + ")"));
        ok = ok && wanted > 0 && done == wanted;
    }
    return ok;
}

#else

bool import_videos(const VideoImportOptions &, const std::function<void(double, const std::string &)> &,
                   std::vector<std::string> *summary) {
    summary->push_back("this build cannot write video files (built without FFmpeg)");
    return false;
}

#endif

}  // namespace valkyrie::movie
