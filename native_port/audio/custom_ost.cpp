#include "native_port/src/vp_settings.h"
#include "native_port/audio/custom_ost.h"

#include <sys/mman.h>
#include <sys/stat.h>

#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <mutex>
#include <thread>
#include <vector>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#elif defined(__linux__)
#include <unistd.h>
#endif

#include "native_port/lift/data_image.h"

#if defined(VALKYRIE_HAVE_FFMPEG_AUDIO)
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/channel_layout.h>
#include <libavutil/opt.h>
#include <libswresample/swresample.h>
}
#endif

namespace valkyrie::audio {
std::string custom_audio_folder(const char *env, const char *name);
namespace {

constexpr int kRate = 48000;

// Live decoded-audio buffers, for the memory log (custom_audio_stats).
std::atomic<long> g_pcm_live{0};
std::atomic<long long> g_pcm_reserved{0};  // bytes of address space reserved
std::atomic<long long> g_pcm_decoded{0};   // bytes actually decoded (resident)
// soundTable (ELF 0xaccd68, 75 x {soundData.cpk ID, length in seconds, play count}): Sound Mode's track list, the
// table CMenuLibSound::Action loads its music from.
constexpr unsigned long kSoundTable = 0xaccd68UL;
constexpr int kTracks = 75;

bool is_file(const std::string &p) {
    struct stat st {};
    return ::stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}
bool is_dir(const std::string &p) {
    struct stat st {};
    return ::stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

std::string exe_dir() {
#if defined(__APPLE__)
    char buf[4096];
    std::uint32_t n = sizeof buf;
    if (_NSGetExecutablePath(buf, &n) == 0) {
        std::string p(buf);
        return p.substr(0, p.find_last_of('/'));
    }
#elif defined(__linux__)
    char buf[4096];
    const ssize_t n = ::readlink("/proc/self/exe", buf, sizeof buf - 1);
    if (n > 0) {
        std::string p(buf, static_cast<std::size_t>(n));
        return p.substr(0, p.find_last_of('/'));
    }
#elif defined(_WIN32)
    return lift_win_exe_dir();
#endif
    return ".";
}

// The PS1 soundtrack imported into custom-bgm; [audio] ps1_music = false keeps the remaster's.
const std::string &ost_dir() {
    static const std::string none;
    static const std::string dir = custom_audio_folder("VALKYRIE_CUSTOM_BGM", "custom-bgm");
    bool on = true;
    vp_settings_bool("audio.ps1_music", &on);
    return on ? dir : none;
}

// The "key": "value" string pairs of a flat JSON object (nested objects are searched too); enough for a track map.
std::vector<std::pair<std::string, std::string>> json_pairs(const std::string &text) {
    std::vector<std::pair<std::string, std::string>> out;
    auto read_string = [&](std::size_t &i, std::string &s) {
        if (i >= text.size() || text[i] != '"') return false;
        s.clear();
        for (++i; i < text.size() && text[i] != '"'; ++i) {
            if (text[i] == '\\' && i + 1 < text.size()) {
                ++i;
                const char c = text[i];
                s += c == 'n' ? '\n' : c == 't' ? '\t' : c;  // \" \\ \/ kept as the character
            } else {
                s += text[i];
            }
        }
        if (i >= text.size()) return false;
        ++i;
        return true;
    };
    auto skip_ws = [&](std::size_t &i) {
        while (i < text.size() && std::isspace(static_cast<unsigned char>(text[i]))) ++i;
    };
    for (std::size_t i = 0; i < text.size();) {
        if (text[i] != '"') {
            ++i;
            continue;
        }
        std::string key, value;
        if (!read_string(i, key)) break;
        skip_ws(i);
        if (i >= text.size() || text[i] != ':') continue;
        ++i;
        skip_ws(i);
        if (i < text.size() && text[i] == '"') {
            if (!read_string(i, value)) break;
            out.emplace_back(key, value);
        }
    }
    return out;
}

// "1", "01", "bgm-01", "bgm_1", "track 1" -> 1; 0 if the key names no number.
int track_of_key(const std::string &key) {
    std::size_t i = 0;
    while (i < key.size() && !std::isdigit(static_cast<unsigned char>(key[i]))) ++i;
    if (i == key.size()) return 0;
    return std::atoi(key.c_str() + i);
}

std::string from_json(const std::string &dir, int track) {
    DIR *d = ::opendir(dir.c_str());
    if (d == nullptr) return {};
    std::vector<std::string> jsons;
    while (dirent *e = ::readdir(d)) {
        const std::string n = e->d_name;
        if (n.size() > 5 && n[0] != '.' && n.compare(n.size() - 5, 5, ".json") == 0) jsons.push_back(dir + "/" + n);
    }
    ::closedir(d);
    for (const std::string &path : jsons) {
        std::FILE *f = std::fopen(path.c_str(), "rb");
        if (f == nullptr) continue;
        std::string text;
        char buf[4096];
        for (std::size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) text.append(buf, n);
        std::fclose(f);
        for (const auto &[key, value] : json_pairs(text)) {
            if (track_of_key(key) != track || value.empty()) continue;
            const std::string file = value[0] == '/' ? value : dir + "/" + value;
            if (is_file(file)) return file;
            std::fprintf(stderr, "[audio] custom OST: %s names %s for track %d, which does not exist\n", path.c_str(),
                         file.c_str(), track);
        }
    }
    return {};
}

#if defined(VALKYRIE_HAVE_FFMPEG_AUDIO)
// Decodes a whole file to 48 kHz stereo int16 on its own thread.
class FfmpegPcm final : public CustomPcm {
public:
    explicit FfmpegPcm(std::string path) : path_(std::move(path)) {}
    ~FfmpegPcm() override {
        stop_ = true;
        if (worker_.joinable()) worker_.join();
        close();
        if (pcm_ != nullptr) {
            ::munmap(pcm_, map_bytes_);
            g_pcm_live.fetch_sub(1);
            g_pcm_reserved.fetch_sub(static_cast<long long>(map_bytes_));
            g_pcm_decoded.fetch_sub(static_cast<long long>(count_.load() * 4));
        }
    }

    bool open() {
        if (avformat_open_input(&fmt_, path_.c_str(), nullptr, nullptr) < 0) return false;
        if (avformat_find_stream_info(fmt_, nullptr) < 0) return false;
        stream_ = av_find_best_stream(fmt_, AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0);
        if (stream_ < 0) return false;
        const AVCodecParameters *par = fmt_->streams[stream_]->codecpar;
        const AVCodec *codec = avcodec_find_decoder(par->codec_id);
        if (codec == nullptr) return false;
        dec_ = avcodec_alloc_context3(codec);
        if (dec_ == nullptr || avcodec_parameters_to_context(dec_, par) < 0 || avcodec_open2(dec_, codec, nullptr) < 0)
            return false;
        AVChannelLayout stereo = AV_CHANNEL_LAYOUT_STEREO;
        if (swr_alloc_set_opts2(&swr_, &stereo, AV_SAMPLE_FMT_S16, kRate, &dec_->ch_layout, dec_->sample_fmt,
                                dec_->sample_rate, 0, nullptr) < 0 ||
            swr_init(swr_) < 0)
            return false;
        // Room for the whole track up front when its length is known, so the mixer can read while this appends.
        const AVStream *st = fmt_->streams[stream_];
        double seconds = 0;
        if (st->duration > 0) seconds = st->duration * av_q2d(st->time_base);
        else if (fmt_->duration > 0) seconds = fmt_->duration / double(AV_TIME_BASE);
        // A bogus header must not reserve hours: 30 minutes at most.
        if (seconds > 1800) seconds = 1800;
        capacity_ = static_cast<std::size_t>((seconds > 0 ? seconds + 2 : 600) * kRate);
        read_loop_tags(st);
        // Anonymous mapping: pages cost memory only once decoded into, so an overestimated length is free (the old
        // zero-filled vector made every voice / SFX of unknown length resident at 115 MB).
        map_bytes_ = capacity_ * 2 * sizeof(std::int16_t);
        void *mem = ::mmap(nullptr, map_bytes_, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (mem == MAP_FAILED) return false;
        pcm_ = static_cast<std::int16_t *>(mem);
        g_pcm_live.fetch_add(1);
        g_pcm_reserved.fetch_add(static_cast<long long>(map_bytes_));
        worker_ = std::thread([this] { run(); });
        return true;
    }

    std::size_t available(bool *finished) const override {
        if (finished != nullptr) *finished = done_.load(std::memory_order_acquire);
        return count_.load(std::memory_order_acquire);
    }
    const std::int16_t *frames() const override { return pcm_; }
    std::size_t loop_start() const override { return loop_start_; }
    std::size_t loop_end() const override { return loop_end_; }

private:
    // LOOPSTART + LOOPLENGTH (or LOOPEND), in samples at the file's rate, from the container's or the stream's tags;
    // converted to 48 kHz output frames.
    void read_loop_tags(const AVStream *st) {
        auto tag = [&](const char *name) -> long long {
            for (const AVDictionary *d : {fmt_->metadata, st->metadata}) {
                if (const AVDictionaryEntry *e = av_dict_get(d, name, nullptr, 0); e != nullptr && e->value != nullptr)
                    return std::atoll(e->value);
            }
            return -1;
        };
        const long long start = tag("LOOPSTART"), length = tag("LOOPLENGTH"), end_tag = tag("LOOPEND");
        const long long end = length > 0 ? start + length : end_tag;
        const int rate = dec_->sample_rate > 0 ? dec_->sample_rate : kRate;
        if (start < 0 || end <= start) return;
        loop_start_ = static_cast<std::size_t>(start * kRate / rate);
        loop_end_ = static_cast<std::size_t>(end * kRate / rate);
    }

    void append(const std::uint8_t *const *in, int in_frames) {
        const std::size_t have = count_.load(std::memory_order_relaxed);
        if (have >= capacity_) return;
        std::uint8_t *out = reinterpret_cast<std::uint8_t *>(pcm_ + have * 2);
        const int room = static_cast<int>(capacity_ - have);
        const int n = swr_convert(swr_, &out, room, in, in_frames);
        if (n > 0) {
            count_.store(have + static_cast<std::size_t>(n), std::memory_order_release);
            g_pcm_decoded.fetch_add(static_cast<long long>(n) * 4);
        }
    }

    void run() {
        AVPacket *pkt = av_packet_alloc();
        AVFrame *frame = av_frame_alloc();
        while (!stop_ && av_read_frame(fmt_, pkt) >= 0) {
            if (pkt->stream_index == stream_ && avcodec_send_packet(dec_, pkt) >= 0) {
                while (avcodec_receive_frame(dec_, frame) >= 0) {
                    append(const_cast<const std::uint8_t *const *>(frame->extended_data), frame->nb_samples);
                }
            }
            av_packet_unref(pkt);
        }
        avcodec_send_packet(dec_, nullptr);
        while (!stop_ && avcodec_receive_frame(dec_, frame) >= 0) {
            append(const_cast<const std::uint8_t *const *>(frame->extended_data), frame->nb_samples);
        }
        append(nullptr, 0);  // flush the resampler
        av_frame_free(&frame);
        av_packet_free(&pkt);
        done_.store(true, std::memory_order_release);
    }

    void close() {
        swr_free(&swr_);
        avcodec_free_context(&dec_);
        avformat_close_input(&fmt_);
    }

    std::string path_;
    AVFormatContext *fmt_ = nullptr;
    AVCodecContext *dec_ = nullptr;
    SwrContext *swr_ = nullptr;
    int stream_ = -1;
    std::int16_t *pcm_ = nullptr;
    std::size_t map_bytes_ = 0;
    std::size_t capacity_ = 0;
    std::size_t loop_start_ = 0, loop_end_ = 0;
    std::atomic<std::size_t> count_{0};
    std::atomic<bool> done_{false};
    std::atomic<bool> stop_{false};
    std::thread worker_;
};
#endif

}  // namespace

std::string custom_audio_folder(const char *env, const char *name) {
    if (const char *e = std::getenv(env); e != nullptr && *e != '\0') {
        return std::strcmp(e, "0") == 0 ? std::string() : std::string(e);
    }
    const std::string n(name);
    std::vector<std::string> candidates = {exe_dir() + "/" + n, exe_dir() + "/../Resources/" + n, n};
#if defined(VALKYRIE_DEV_ASSET_ROOT)
    candidates.push_back(std::string(VALKYRIE_DEV_ASSET_ROOT) + "/../../" + n);
#endif
    for (const std::string &c : candidates) {
        if (is_dir(c)) return c;
    }
    return std::string();
}

bool custom_audio_is_file(const std::string &path) { return is_file(path); }

void custom_audio_stats(long *live, long long *decoded_bytes, long long *reserved_bytes) {
    if (live != nullptr) *live = g_pcm_live.load();
    if (decoded_bytes != nullptr) *decoded_bytes = g_pcm_decoded.load();
    if (reserved_bytes != nullptr) *reserved_bytes = g_pcm_reserved.load();
}

std::shared_ptr<CustomPcm> custom_audio_decode(const std::string &path) {
#if defined(VALKYRIE_HAVE_FFMPEG_AUDIO)
    auto pcm = std::make_shared<FfmpegPcm>(path);
    if (!pcm->open()) return nullptr;
    return pcm;
#else
    (void)path;
    return nullptr;
#endif
}

int custom_ost_track_of_cpk_id(int cpk_id) {
    for (int i = 0; i < kTracks; ++i) {
        std::int32_t id;
        std::memcpy(&id, &LIFT_DATA_AT(kSoundTable + static_cast<unsigned long>(i) * 12), sizeof id);
        if (id == cpk_id) return i + 1;
    }
    return 0;
}

std::string custom_ost_file(int track) {
    if (track <= 0) return {};
    static const char *const kExt[] = {"mp3", "wav", "flac", "ogg", "MP3", "WAV", "FLAC", "OGG"};
    for (const std::string *dir : {&ost_dir()}) {
        if (dir->empty()) continue;
        if (std::string f = from_json(*dir, track); !f.empty()) return f;
        for (const char *fmt : {"%s/bgm-%02d.%s", "%s/bgm-%d.%s"}) {
            for (const char *ext : kExt) {
                std::string p(dir->size() + 32, '\0');
                p.resize(static_cast<std::size_t>(std::snprintf(p.data(), p.size(), fmt, dir->c_str(), track, ext)));
                if (is_file(p)) return p;
            }
        }
    }
    return {};
}

std::shared_ptr<CustomPcm> custom_ost_open(const std::string &path) {
#if defined(VALKYRIE_HAVE_FFMPEG_AUDIO)
    // The last track stays decoded, so replaying it (Sound Mode, a scene's music coming back) starts at once.
    static std::mutex mu;
    static std::string last_path;
    static std::int64_t last_mtime = 0;
    static std::shared_ptr<CustomPcm> last;
    struct stat st {};
    if (::stat(path.c_str(), &st) != 0) return nullptr;
    std::lock_guard<std::mutex> lock(mu);
    if (last && last_path == path && last_mtime == static_cast<std::int64_t>(st.st_mtime)) return last;
    last.reset();
    auto pcm = std::make_shared<FfmpegPcm>(path);
    if (!pcm->open()) {
        std::fprintf(stderr, "[audio] custom OST: cannot decode %s; the game's music plays\n", path.c_str());
        return nullptr;
    }
    last = pcm;
    last_path = path;
    last_mtime = static_cast<std::int64_t>(st.st_mtime);
    return last;
#else
    (void)path;
    static bool warned = false;
    if (!warned) std::fprintf(stderr, "[audio] custom OST: this build has no FFmpeg audio decoding\n");
    warned = true;
    return nullptr;
#endif
}

}  // namespace valkyrie::audio
