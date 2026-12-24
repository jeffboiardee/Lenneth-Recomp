#include "native_port/ps1/ps1_audio_file.h"

#include <cstdio>
#include <cstring>
#include <filesystem>

#if defined(VALKYRIE_HAVE_FFMPEG_AUDIO)
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/channel_layout.h>
#include <libavutil/dict.h>
#include <libavutil/error.h>
}
#endif

namespace valkyrie::ps1 {
namespace {

namespace fs = std::filesystem;

fs::path u8(const std::string &s) {
#if defined(__cpp_char8_t)
    return fs::path(std::u8string(s.begin(), s.end()));
#else
    return fs::u8path(s);
#endif
}

bool finish(const std::string &tmp, const std::string &path, std::string *error) {
    std::error_code ec;
    fs::rename(u8(tmp), u8(path), ec);
    if (ec) {
        fs::remove(u8(tmp), ec);
        *error = "cannot rename " + tmp + " to " + path;
        return false;
    }
    return true;
}

std::FILE *open_write(const std::string &path) {
#if defined(_WIN32)
    return _wfopen(u8(path).wstring().c_str(), L"wb");
#else
    return std::fopen(path.c_str(), "wb");
#endif
}

}  // namespace

bool write_wav(const std::string &path, int rate, int channels, const std::int16_t *pcm, std::size_t frames,
               std::string *error) {
    const std::string tmp = path + ".part";
    std::FILE *f = open_write(tmp);
    if (f == nullptr) {
        *error = "cannot write " + tmp;
        return false;
    }
    auto w32 = [&](std::uint32_t v) { std::fwrite(&v, 4, 1, f); };
    auto w16 = [&](std::uint16_t v) { std::fwrite(&v, 2, 1, f); };
    const std::uint32_t bytes = static_cast<std::uint32_t>(frames * channels * 2);
    std::fwrite("RIFF", 1, 4, f);
    w32(36 + bytes);
    std::fwrite("WAVEfmt ", 1, 8, f);
    w32(16);
    w16(1);
    w16(static_cast<std::uint16_t>(channels));
    w32(static_cast<std::uint32_t>(rate));
    w32(static_cast<std::uint32_t>(rate * channels * 2));
    w16(static_cast<std::uint16_t>(channels * 2));
    w16(16);
    std::fwrite("data", 1, 4, f);
    w32(bytes);
    const bool ok = std::fwrite(pcm, 2, frames * channels, f) == frames * channels;
    if (std::fclose(f) != 0 || !ok) {
        *error = "cannot write " + tmp;
        return false;
    }
    return finish(tmp, path, error);
}

#if defined(VALKYRIE_HAVE_FFMPEG_AUDIO)

bool flac_available() { return avcodec_find_encoder(AV_CODEC_ID_FLAC) != nullptr && av_guess_format("flac", nullptr, nullptr); }

bool write_flac(const std::string &path, int rate, int channels, const std::int16_t *pcm, std::size_t frames,
                const AudioTags &tags, std::string *error) {
    const std::string tmp = path + ".part";
    const AVCodec *codec = avcodec_find_encoder(AV_CODEC_ID_FLAC);
    if (codec == nullptr) {
        *error = "this build's FFmpeg has no FLAC encoder";
        return false;
    }
    AVFormatContext *oc = nullptr;
    if (avformat_alloc_output_context2(&oc, nullptr, "flac", tmp.c_str()) < 0 || oc == nullptr) {
        *error = "this build's FFmpeg has no FLAC muxer";
        return false;
    }
    AVCodecContext *cc = avcodec_alloc_context3(codec);
    AVFrame *frame = av_frame_alloc();
    AVPacket *pkt = av_packet_alloc();
    bool ok = false;
    auto fail = [&](const char *what) {
        *error = std::string(what) + " (" + tmp + ")";
        return false;
    };
    // The body runs once; break leaves it with ok = false.
    do {
        AVStream *st = avformat_new_stream(oc, nullptr);
        if (st == nullptr || cc == nullptr || frame == nullptr || pkt == nullptr) {
            fail("out of memory");
            break;
        }
        cc->sample_fmt = AV_SAMPLE_FMT_S16;
        cc->sample_rate = rate;
        av_channel_layout_default(&cc->ch_layout, channels);
        cc->time_base = AVRational{1, rate};
        cc->compression_level = 8;
        if (oc->oformat->flags & AVFMT_GLOBALHEADER) cc->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
        if (avcodec_open2(cc, codec, nullptr) < 0) {
            fail("cannot start the FLAC encoder");
            break;
        }
        if (avcodec_parameters_from_context(st->codecpar, cc) < 0) {
            fail("cannot set up the FLAC stream");
            break;
        }
        st->time_base = cc->time_base;
        for (const auto &t : tags) av_dict_set(&oc->metadata, t.first.c_str(), t.second.c_str(), 0);
        if (avio_open(&oc->pb, tmp.c_str(), AVIO_FLAG_WRITE) < 0) {
            fail("cannot write");
            break;
        }
        if (avformat_write_header(oc, nullptr) < 0) {
            fail("cannot write the FLAC header");
            break;
        }
        const int frame_size = cc->frame_size > 0 ? cc->frame_size : 4608;
        bool failed = false;
        auto drain = [&]() {
            while (true) {
                const int r = avcodec_receive_packet(cc, pkt);
                if (r == AVERROR(EAGAIN) || r == AVERROR_EOF) return true;
                if (r < 0) return false;
                av_packet_rescale_ts(pkt, cc->time_base, st->time_base);
                pkt->stream_index = st->index;
                if (av_interleaved_write_frame(oc, pkt) < 0) return false;
            }
        };
        for (std::size_t at = 0; at < frames && !failed; at += static_cast<std::size_t>(frame_size)) {
            const int n = static_cast<int>(std::min<std::size_t>(static_cast<std::size_t>(frame_size), frames - at));
            av_frame_unref(frame);
            frame->nb_samples = n;
            frame->format = AV_SAMPLE_FMT_S16;
            frame->sample_rate = rate;
            av_channel_layout_copy(&frame->ch_layout, &cc->ch_layout);
            if (av_frame_get_buffer(frame, 0) < 0) {
                failed = true;
                break;
            }
            std::memcpy(frame->data[0], pcm + at * channels, static_cast<std::size_t>(n) * channels * 2);
            frame->pts = static_cast<std::int64_t>(at);
            failed = avcodec_send_frame(cc, frame) < 0 || !drain();
        }
        if (failed || avcodec_send_frame(cc, nullptr) < 0 || !drain()) {
            fail("FLAC encoding failed");
            break;
        }
        if (av_write_trailer(oc) < 0) {
            fail("cannot finish the FLAC file");
            break;
        }
        ok = true;
    } while (false);
    if (oc != nullptr && oc->pb != nullptr) avio_closep(&oc->pb);
    av_packet_free(&pkt);
    av_frame_free(&frame);
    avcodec_free_context(&cc);
    avformat_free_context(oc);
    if (!ok) {
        std::error_code ec;
        fs::remove(u8(tmp), ec);
        return false;
    }
    return finish(tmp, path, error);
}

#else

bool flac_available() { return false; }

bool write_flac(const std::string &, int, int, const std::int16_t *, std::size_t, const AudioTags &,
                std::string *error) {
    *error = "this build has no FFmpeg (needed for FLAC)";
    return false;
}

#endif

}  // namespace valkyrie::ps1
