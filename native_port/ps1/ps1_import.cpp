#include "native_port/ps1/ps1_import.h"

#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <memory>
#include <mutex>
#include <thread>

#include "native_port/audio/sound_mixer.h"
#include "native_port/lift/cpk_archive.h"
#include "native_port/lift/data_image.h"
#include "native_port/ps1/ps1_audio_file.h"
#include "native_port/ps1/ps1_driver.h"
#include "native_port/ps1/ps1_sounds.h"
#include "native_port/ps1/ps1_spu.h"
#include "native_port/ps1/vp_disc.h"

namespace valkyrie::ps1 {
namespace {

namespace fs = std::filesystem;

fs::path u8(const std::string &s) { return fs::u8path(s); }
bool exists(const std::string &p) {
    std::error_code ec;
    return fs::exists(u8(p), ec);
}
bool make_dirs(const std::string &p) {
    std::error_code ec;
    fs::create_directories(u8(p), ec);
    return fs::is_directory(u8(p), ec);
}
std::string fmt(const char *f, ...) __attribute__((format(printf, 1, 2)));
std::string fmt(const char *f, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, f);
    std::vsnprintf(buf, sizeof buf, f, ap);
    va_end(ap);
    return buf;
}

int worker_count(int asked, int cap) {
    if (asked > 0) return asked;
    const unsigned hw = std::thread::hardware_concurrency();
    return std::max(1, std::min(cap, hw > 1 ? static_cast<int>(hw) - 1 : 1));
}

// Runs job(i) for i in [0, n) on `workers` threads, each with its own state made by make_state() (a disc handle).
template <class State, class Make, class Job>
void parallel(int n, int workers, Make make_state, Job job) {
    std::atomic<int> next{0};
    std::vector<std::thread> threads;
    for (int w = 0; w < std::min(workers, n); ++w) {
        threads.emplace_back([&]() {
            std::unique_ptr<State> st = make_state();
            for (int i; (i = next.fetch_add(1)) < n;) job(st.get(), i);
        });
    }
    for (std::thread &t : threads) t.join();
}

// Opens the first image of `paths` that is a disc of `region`; `disc_no` 0 takes either disc.
std::unique_ptr<VpDisc> open_disc(const std::vector<std::string> &paths, Region region, int disc_no = 0) {
    for (const std::string &p : paths) {
        auto d = std::make_unique<VpDisc>();
        if (d->open(p) && d->region() == region && (disc_no == 0 || d->disc_number() == disc_no)) return d;
    }
    return nullptr;
}

std::vector<std::int16_t> normalise(const std::vector<float> &x, double peak_to) {
    double peak = 0;
    for (float v : x) peak = std::max(peak, static_cast<double>(std::fabs(v)));
    std::vector<std::int16_t> out(x.size());
    const double g = peak > 0 ? peak_to * 32767.0 / peak : 0;
    for (std::size_t i = 0; i < x.size(); ++i) out[i] = static_cast<std::int16_t>(std::lround(x[i] * g));
    return out;
}

// ---- system sound effects --------------------------------------------------------------------------------------------

// The system effects whose driver renders match the Android sounds (soundData ID = 172 + effect number); the others
// play notes that differ from the Android recordings, or need a bank the game loads elsewhere.
constexpr int kSystemEffectIds[] = {
    172, 173, 174, 175, 177, 178, 179, 180, 181, 182, 183, 185, 186, 187, 188, 192, 194, 195, 196, 199, 200, 201, 204,
    205, 218, 219, 222, 228, 229, 230, 231, 232, 233, 234, 235, 237, 243, 247, 248, 249, 250, 254, 255, 256, 257, 259,
    260, 261, 262, 263, 264, 268, 269, 270, 271, 277, 278, 281, 284, 285, 287, 290, 291, 292, 293, 294, 295, 296, 298,
    305, 306, 307, 309, 310, 311, 314, 315, 317, 318, 319, 323, 324, 327, 328, 330, 332, 336, 340, 349, 353, 357, 373,
    375, 376};
// Lenneth's own voice among the system effects (her grunts and cries), which differ between the releases.
constexpr int kVoiceEffectIds[] = {373, 374, 375, 376};
// Levels. The system effects share one gain on the driver's output, so they keep the PS1's balance between them (the
// loudest are brought down to 0.966); Lenneth's Japanese voice effects are each brought to 0.966, as make_undub.py does.
constexpr double kEffectPeak = 0.966;
constexpr double kSystemEffectGain = 2.1627;

// `gain`, lowered for an effect that would peak above kEffectPeak.
std::vector<std::int16_t> scale(const std::vector<float> &x, double gain) {
    double peak = 0;
    for (float v : x) peak = std::max(peak, static_cast<double>(std::fabs(v)));
    if (peak * gain > kEffectPeak * 32767.0) gain = kEffectPeak * 32767.0 / peak;
    std::vector<std::int16_t> out(x.size());
    for (std::size_t i = 0; i < x.size(); ++i)
        out[i] = static_cast<std::int16_t>(std::clamp<long>(std::lround(x[i] * gain), -32768, 32767));
    return out;
}

// Renders effects `ids` from `disc` into folder/se-<ID>.wav. Returns the number written; `kept` counts files left.
// gain > 0: that gain on the driver's output; 0: each effect normalised to kEffectPeak.
int render_effects(VpDisc &disc, const int *ids, int count, double gain, const std::string &folder, bool overwrite,
                   int *kept, int *silent, std::string *error, const std::function<void(int)> &step) {
    DriverState st;
    if (!boot_driver(disc, true, &st, error)) return 0;
    int written = 0;
    for (int i = 0; i < count; ++i) {
        const std::string path = folder + "/se-" + std::to_string(ids[i]) + ".wav";
        if (!overwrite && exists(path)) {
            ++*kept;
        } else {
            const std::vector<float> y = render_system_effect(st, ids[i] - 172);
            if (y.empty()) {
                ++*silent;
            } else {
                const std::vector<std::int16_t> pcm = gain > 0 ? scale(y, gain) : normalise(y, kEffectPeak);
                std::string err;
                if (write_wav(path, 44100, 2, pcm.data(), pcm.size() / 2, &err)) ++written;
                else *error = err;
            }
        }
        step(i + 1);
    }
    return written;
}

// ---- music ---------------------------------------------------------------------------------------------------------

constexpr unsigned long kSoundTable = 0xaccd68UL;  // 75 x {soundData.cpk ID, seconds, play count} (Sound Mode)
constexpr unsigned long kBgmTable = 0x8f6bf0UL;    // 80 x {file number, soundData.cpk ID} (CCD::changeBGMNo)
constexpr int kFirstMusicFile = 2212;              // entry i of the BGM table is PS1 file 2212 + i
constexpr double kHeadroomDb = 3.0;                // below the Android track's level (RMS)
constexpr double kTailSeconds = 5.0;

struct Track {
    int number = 0, cpk_id = 0, file = -1, seconds = 0;
};

std::vector<Track> track_map() {
    std::vector<Track> out;
    auto i32 = [](unsigned long vaddr) {
        std::int32_t v;
        std::memcpy(&v, &LIFT_DATA_AT(vaddr), 4);
        return v;
    };
    for (int k = 0; k < 75; ++k) {
        Track t;
        t.number = k + 1;
        t.cpk_id = i32(kSoundTable + 12 * k);
        t.seconds = i32(kSoundTable + 12 * k + 4);
        for (int i = 0; i < 80; ++i) {
            if (i32(kBgmTable + 8 * i + 4) == t.cpk_id) {
                t.file = kFirstMusicFile + i;
                break;
            }
        }
        out.push_back(t);
    }
    return out;
}

// RMS and loop length (seconds, 0 = no loop) of the Android version of a track.
bool hca_info(const valkyrie::cpk::Archive &cpk, int cpk_id, double *rms, double *loop_s) {
    const valkyrie::cpk::Entry *e = cpk.find_by_id(static_cast<std::uint32_t>(cpk_id));
    if (e == nullptr) return false;
    static std::mutex read_mu;  // the archive reads through one FILE*
    std::vector<unsigned char> d;
    {
        std::lock_guard<std::mutex> lock(read_mu);
        d = cpk.read(*e);
    }
    auto find = [&](const char *tag, std::size_t limit) -> long {
        const std::size_t n = std::min(limit, d.size());
        for (std::size_t i = 0; i + 4 <= n; ++i)
            if (std::memcmp(d.data() + i, tag, 4) == 0) return static_cast<long>(i);
        return -1;
    };
    auto be32 = [&](std::size_t at) {
        return static_cast<std::uint32_t>(d[at]) << 24 | static_cast<std::uint32_t>(d[at + 1]) << 16 |
               static_cast<std::uint32_t>(d[at + 2]) << 8 | d[at + 3];
    };
    const long f = find("fmt\0", 0x200);
    if (f < 0 || static_cast<std::size_t>(f) + 8 > d.size()) return false;
    const int rate = static_cast<int>(static_cast<std::uint32_t>(d[f + 5]) << 16 | static_cast<std::uint32_t>(d[f + 6]) << 8 | d[f + 7]);
    *loop_s = 0;
    const long l = find("loop", 0x200);
    if (l >= 0 && rate > 0 && static_cast<std::size_t>(l) + 12 <= d.size())
        *loop_s = (static_cast<double>(be32(l + 8)) - be32(l + 4)) * 1024.0 / rate;
    std::vector<float> x;
    int r = 0;
    if (!valkyrie::audio::decode_hca_stereo(d.data(), d.size(), &x, &r) || x.empty()) return false;
    double sq = 0;
    for (float v : x) sq += static_cast<double>(v) * v;
    *rms = std::sqrt(sq / static_cast<double>(x.size()));
    return true;
}

// ---- Japanese voices -------------------------------------------------------------------------------------------------

struct VoicePair {
    int cpk_id, file;
};
constexpr VoicePair kJpVoices[] = {
#include "native_port/ps1/jp_voice_map.inc"
};

// (sample rate, ADPCM) of a Japanese voice file: u32 header size h (0x1c-0x28, the sequence that plays the tone),
// u32 0x80000004; at h a tone record: u16 +4 offset of the ADPCM data from h, +0x1c ADPCM length, +0x21 note.
bool parse_voice(const std::vector<unsigned char> &d, int *rate, std::size_t *start, std::size_t *length) {
    if (d.size() < 0x60) return false;
    std::uint32_t h, magic;
    std::memcpy(&h, d.data(), 4);
    std::memcpy(&magic, d.data() + 4, 4);
    if (magic != 0x80000004u || (h != 0x1c && h != 0x20 && h != 0x24 && h != 0x28)) return false;
    std::uint16_t off;
    std::uint32_t len;
    std::memcpy(&off, d.data() + h + 4, 2);
    std::memcpy(&len, d.data() + h + 0x1c, 4);
    const int note = d[h + 0x21];
    double pitch;
    switch (note) {  // SPU pitch by the tone's note byte (the three the voice files use; others by semitones)
    case 0xf4: pitch = 0x837; break;
    case 0xee: pitch = 0x5ce; break;
    case 0xe8: pitch = 0x41b; break;
    default: pitch = std::round(0x837 * std::pow(2.0, (((note - 0xf4 + 128) % 256 + 256) % 256 - 128) / 12.0));
    }
    *start = h + off;
    if (*start >= d.size()) return false;
    *length = std::min<std::size_t>(len, d.size() - *start);
    if (*length == 0) return false;
    *rate = static_cast<int>(std::lround(pitch * 44100 / 4096));
    return true;
}

// PS1 SPU ADPCM to 16-bit mono, played straight through to the first end flag.
std::vector<std::int16_t> decode_voice(const unsigned char *a, std::size_t n) {
    static const int kF[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};
    std::vector<std::int16_t> out;
    int s1 = 0, s2 = 0;
    for (std::size_t o = 0; o + 16 <= n; o += 16) {
        const int sf = a[o], fl = a[o + 1];
        int shift = sf & 15;
        if (shift > 12) shift = 9;
        int f = sf >> 4;
        if (f > 4) f = 0;
        for (int i = 0; i < 28; ++i) {
            const int nib = (a[o + 2 + (i >> 1)] >> ((i & 1) << 2)) & 15;
            int v = ((nib << 12) - ((nib & 8) << 13)) >> shift;
            v += (s1 * kF[f][0] + s2 * kF[f][1] + 32) >> 6;
            v = std::clamp(v, -32768, 32767);
            out.push_back(static_cast<std::int16_t>(v));
            s2 = s1;
            s1 = v;
        }
        if (fl & 1) break;
    }
    return out;
}

// Weights of the parts in the progress fraction (rough share of the time each takes).
struct Parts {
    double sfx = 0, music = 0, voices = 0;
    double total() const { return sfx + music + voices; }
};

}  // namespace

bool run_import(const ImportOptions &o, const ImportProgress &progress, std::vector<std::string> *summary) {
    Parts w;
    if (o.sound_effects) w.sfx = 1;
    if (o.music) w.music = 6;
    if (o.japanese_voices) w.voices = 1.5;
    const double total = std::max(w.total(), 1e-9);
    std::mutex mu;
    double base = 0;  // weight of the parts finished
    auto report = [&](double part_weight, double frac, const std::string &line) {
        std::lock_guard<std::mutex> lock(mu);
        progress(std::min(1.0, (base + part_weight * frac) / total), line);
    };
    bool all_ok = true;

    // A part whose files are all there already (and no --overwrite) is skipped: its files are kept as they are, and
    // the slow steps (the sound comparison, booting the sound driver) do not run again.
    auto all_exist = [](const std::string &folder, const char *prefix, const int *ids, int count, const char *ext) {
        for (int i = 0; i < count; ++i)
            if (!exists(folder + "/" + prefix + std::to_string(ids[i]) + ext)) return false;
        return true;
    };
    const int n_system = static_cast<int>(sizeof kSystemEffectIds / sizeof kSystemEffectIds[0]);
    const bool sfx_done = !o.overwrite && exists(o.sound_cache) &&
                          all_exist(o.sfx_folder, "se-", kSystemEffectIds, n_system, ".wav");

    // ---- sound effects (US disc) ----
    if (o.sound_effects && sfx_done) {
        const std::string line = fmt("sound effects: already imported, %d system sounds kept", n_system);
        base += w.sfx;
        report(0, 0, line);
        summary->push_back(line);
    } else if (o.sound_effects) {
        std::string line;
        auto disc = open_disc(o.us_discs, Region::kUS, 1);
        if (!disc) disc = open_disc(o.us_discs, Region::kUS);
        if (!disc) {
            line = "sound effects: no US Valkyrie Profile disc given";
            all_ok = false;
        } else {
            report(w.sfx, 0, "sound effects: comparing the PS1 sounds with the game's");
            const ImportStats st = import_sounds(o.us_discs, o.sound_cpk, o.sound_cache, [&](const std::string &l) {
                report(w.sfx, 0.1, "sound effects: " + l);
            });
            std::string cache_line;
            if (!st.error.empty()) {
                cache_line = "PS1 sound comparison failed (" + st.error + ")";
                all_ok = false;
            } else {
                cache_line = fmt("%d PS1 sounds replace the game's", st.replaced);
            }
            int kept = 0, silent = 0, written = 0;
            std::string err;
            const int n = static_cast<int>(sizeof kSystemEffectIds / sizeof kSystemEffectIds[0]);
            if (make_dirs(o.sfx_folder)) {
                written = render_effects(*disc, kSystemEffectIds, n, kSystemEffectGain, o.sfx_folder, o.overwrite, &kept, &silent, &err,
                                         [&](int i) {
                                             report(w.sfx, 0.4 + 0.6 * i / n, fmt("sound effects: system sound %d of %d", i, n));
                                         });
            } else {
                err = "cannot create " + o.sfx_folder;
            }
            if (!err.empty()) all_ok = false;
            line = "sound effects: " + cache_line + fmt("; %d system sounds rendered", written) +
                   (kept ? fmt(", %d kept", kept) : std::string()) + (err.empty() ? "" : " (" + err + ")");
        }
        base += w.sfx;
        report(0, 0, line);
        summary->push_back(line);
    }

    // ---- music (US disc) ----
    if (o.music) {
        std::string line;
        auto probe = open_disc(o.us_discs, Region::kUS);
        valkyrie::cpk::Archive cpk;
        if (!probe) {
            line = "music: no US Valkyrie Profile disc given";
            all_ok = false;
        } else if (!flac_available()) {
            line = "music: this build cannot write FLAC files";
            all_ok = false;
        } else if (!cpk.open(o.sound_cpk)) {
            line = "music: cannot open " + o.sound_cpk;
            all_ok = false;
        } else if (!make_dirs(o.bgm_folder)) {
            line = "music: cannot create " + o.bgm_folder;
            all_ok = false;
        } else {
            std::vector<Track> todo;
            int kept = 0;
            for (const Track &t : track_map()) {
                if (t.file < 0) continue;  // a track with no PS1 version (PSP additions)
                if (!o.overwrite && exists(o.bgm_folder + fmt("/bgm-%02d.flac", t.number))) {
                    ++kept;
                    continue;
                }
                todo.push_back(t);
            }
            std::sort(todo.begin(), todo.end(), [](const Track &a, const Track &b) { return a.seconds > b.seconds; });
            std::atomic<int> done{0}, written{0}, failed{0};
            std::string first_error;
            const int n = static_cast<int>(todo.size());
            const std::vector<std::string> paths = o.us_discs;
            parallel<VpDisc>(
                n, worker_count(o.jobs, 4), [&]() { return open_disc(paths, Region::kUS); },
                [&](VpDisc *disc, int i) {
                    const Track &t = todo[i];
                    std::string err;
                    bool ok = false;
                    double hrms = 0, hloop = 0;
                    if (disc == nullptr) {
                        err = "cannot open the disc";
                    } else if (!hca_info(cpk, t.cpk_id, &hrms, &hloop)) {
                        err = "the game's version of the track is unreadable";
                    } else {
                        SongCapture cap;
                        if (capture_song(*disc, t.file, hloop, &cap, &err)) {
                            std::vector<std::pair<std::uint32_t, std::uint32_t>> cands = cap.candidates;
                            if (cands.empty()) cands.emplace_back(0, 0);
                            MusicRender r;
                            std::uint32_t period = 0;
                            bool rendered = false;
                            for (const auto &c : cands) {
                                if (!render_music(cap.targets, cap.spuram, cap.events, c.first, c.second, cap.end_tick,
                                                  kTailSeconds, &r, &err)) {
                                    rendered = false;
                                    break;
                                }
                                rendered = true;
                                period = c.second;
                                if (c.second == 0 || r.seam < 0.01) break;
                            }
                            if (rendered) {
                                const double gain = r.rms > 0 ? hrms / r.rms * std::pow(10.0, -kHeadroomDb / 20) : 1.0;
                                const std::vector<std::int16_t> pcm = limit_to_pcm16(r.out, gain, std::pow(10.0, -0.3 / 20));
                                AudioTags tags = {
                                    {"TITLE", fmt("Valkyrie Profile (PS1) - Sound Mode %02d", t.number)},
                                    {"COMMENT", fmt("Rendered from the player's own disc (VALKYRIE.BIN file %d)", t.file)}};
                                if (period) {
                                    tags.emplace_back("LOOPSTART", std::to_string(r.loop_start));
                                    tags.emplace_back("LOOPLENGTH", std::to_string(r.loop_end - r.loop_start));
                                }
                                ok = write_flac(o.bgm_folder + fmt("/bgm-%02d.flac", t.number), 44100, 2, pcm.data(),
                                                pcm.size() / 2, tags, &err);
                            }
                        }
                    }
                    if (ok) {
                        ++written;
                    } else {
                        ++failed;
                        std::lock_guard<std::mutex> lock(mu);
                        if (first_error.empty()) first_error = fmt("track %02d: ", t.number) + err;
                    }
                    const int d = ++done;
                    report(w.music, static_cast<double>(d) / n,
                           fmt("music: track %02d %s (%d of %d)", t.number, ok ? "done" : "FAILED", d, n));
                });
            line = fmt("music: %d tracks rendered", written.load()) + (kept ? fmt(", %d kept", kept) : std::string());
            if (failed) {
                line += fmt(", %d failed (%s)", failed.load(), first_error.c_str());
                all_ok = false;
            }
        }
        base += w.music;
        report(0, 0, line);
        summary->push_back(line);
    }

    // ---- Japanese voices (JP discs) ----
    bool voices_done = !o.overwrite && all_exist(o.undub_folder, "se-", kVoiceEffectIds, 4, ".wav");
    for (const VoicePair &v : kJpVoices) {
        if (!voices_done) break;
        voices_done = exists(o.undub_folder + "/vo-" + std::to_string(v.cpk_id) + ".flac");
    }
    if (o.japanese_voices && voices_done) {
        const std::string line = fmt("Japanese voices: already imported, %d lines kept",
                                     static_cast<int>(sizeof kJpVoices / sizeof kJpVoices[0]));
        base += w.voices;
        report(0, 0, line);
        summary->push_back(line);
    } else if (o.japanese_voices) {
        std::string line;
        std::vector<std::unique_ptr<VpDisc>> discs;
        for (const std::string &p : o.jp_discs) {
            auto d = std::make_unique<VpDisc>();
            if (d->open(p) && d->region() == Region::kJapan) discs.push_back(std::move(d));
        }
        if (discs.empty()) {
            line = "Japanese voices: no Japanese Valkyrie Profile disc given";
            all_ok = false;
        } else if (!flac_available()) {
            line = "Japanese voices: this build cannot write FLAC files";
            all_ok = false;
        } else if (!make_dirs(o.undub_folder)) {
            line = "Japanese voices: cannot create " + o.undub_folder;
            all_ok = false;
        } else {
            const int n = static_cast<int>(sizeof kJpVoices / sizeof kJpVoices[0]);
            std::atomic<int> done{0}, written{0}, kept{0}, missing{0}, bad{0};
            const std::vector<std::string> paths = o.jp_discs;
            struct Discs {
                std::vector<std::unique_ptr<VpDisc>> d;
            };
            parallel<Discs>(
                n, worker_count(o.jobs, 8),
                [&]() {
                    auto s = std::make_unique<Discs>();
                    for (const std::string &p : paths) {
                        auto d = std::make_unique<VpDisc>();
                        if (d->open(p) && d->region() == Region::kJapan) s->d.push_back(std::move(d));
                    }
                    return s;
                },
                [&](Discs *s, int i) {
                    const VoicePair &v = kJpVoices[i];
                    const std::string out = o.undub_folder + "/vo-" + std::to_string(v.cpk_id) + ".flac";
                    if (!o.overwrite && exists(out)) {
                        ++kept;
                    } else {
                        std::vector<unsigned char> data;
                        bool found = false;
                        for (auto &d : s->d) {
                            if (d->file(v.file, &data)) {
                                found = true;
                                break;
                            }
                        }
                        int rate = 0;
                        std::size_t start = 0, length = 0;
                        if (!found) {
                            ++missing;
                        } else if (!parse_voice(data, &rate, &start, &length)) {
                            ++bad;
                        } else {
                            const std::vector<std::int16_t> pcm = decode_voice(data.data() + start, length);
                            std::string err;
                            if (!pcm.empty() &&
                                write_flac(out, rate, 1, pcm.data(), pcm.size(),
                                           {{"COMMENT", fmt("Valkyrie Profile (PS1, Japan) VALKYRIE.BIN file %d", v.file)}}, &err))
                                ++written;
                            else
                                ++bad;
                        }
                    }
                    const int d = ++done;
                    if (d % 50 == 0 || d == n)
                        report(w.voices, 0.9 * d / n, fmt("Japanese voices: %d of %d lines", d, n));
                });
            // Lenneth's Japanese grunts and cries (system sound effects 201-204).
            int fx_kept = 0, fx_silent = 0, fx_written = 0;
            std::string fx_err;
            report(w.voices, 0.92, "Japanese voices: Lenneth's voice effects");
            fx_written = render_effects(*discs.front(), kVoiceEffectIds, 4, 0, o.undub_folder, o.overwrite, &fx_kept,
                                        &fx_silent, &fx_err, [](int) {});
            line = fmt("Japanese voices: %d lines written", written.load()) +
                   (kept ? fmt(", %d kept", kept.load()) : std::string()) +
                   (missing ? fmt(", %d not on the discs given (give both discs)", missing.load()) : std::string()) +
                   (bad ? fmt(", %d unreadable", bad.load()) : std::string()) +
                   fmt("; %d voice effects", fx_written + fx_kept);
            if (bad || !fx_err.empty()) all_ok = false;
        }
        base += w.voices;
        report(0, 0, line);
        summary->push_back(line);
    }
    return all_ok;
}

}  // namespace valkyrie::ps1
