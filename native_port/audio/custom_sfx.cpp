#include "native_port/audio/custom_sfx.h"
#include "native_port/src/vp_settings.h"

#include <dirent.h>

#include <chrono>
#include <cstdlib>
#include <cstdio>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

namespace valkyrie::audio {
namespace {

constexpr int kMaxId = 4096;

// The PS1 sound effects imported into custom-sfx; [audio] ps1_sound_effects = false keeps the remaster's.
const std::string &sfx_dir() {
    static const std::string none;
    static const std::string &dir = *new std::string(custom_audio_folder("VALKYRIE_CUSTOM_SFX", "custom-sfx"));
    bool on = true;
    vp_settings_bool("audio.ps1_sound_effects", &on);
    return on ? dir : none;
}

// Never destroyed: the preload thread may still be decoding when the process exits.
std::mutex &g_mu = *new std::mutex;
auto &g_decoded = *new std::unordered_map<std::string, std::shared_ptr<CustomPcm>>;  // by file; null = failed

const std::string &undub_folder();  // below
const std::string &undub_dir();

// se-<id>.<ext> in a folder, looked up once per ID (the game plays the same few sounds over and over); each folder
// has its own cache.
std::string se_lookup(const std::string &dir, int cpk_id, std::unordered_map<int, std::string> &known) {
    if (dir.empty()) return {};
    if (auto it = known.find(cpk_id); it != known.end()) return it->second;
    std::string found;
    for (const char *ext : {"wav", "flac", "ogg", "mp3", "WAV", "FLAC", "OGG", "MP3"}) {
        const std::string p = dir + "/se-" + std::to_string(cpk_id) + "." + ext;
        if (custom_audio_is_file(p)) {
            found = p;
            break;
        }
    }
    known[cpk_id] = found;
    return found;
}

std::mutex &g_se_mu = *new std::mutex;
auto &g_se_sfx = *new std::unordered_map<int, std::string>;
auto &g_se_undub = *new std::unordered_map<int, std::string>;

}  // namespace

// With Undub on, se-<id> in custom-undub (the Japanese release's own sounds, e.g. Lenneth's voice in effects 373, 375
// and 376) comes first; then custom-sfx.
std::string custom_sfx_file(int cpk_id) {
    if (cpk_id < 0 || cpk_id >= kMaxId) return {};
    const std::string &ud = undub_dir();
    std::lock_guard<std::mutex> lock(g_se_mu);
    if (std::string p = se_lookup(ud, cpk_id, g_se_undub); !p.empty()) return p;
    return se_lookup(sfx_dir(), cpk_id, g_se_sfx);
}

bool custom_sfx_possible(int cpk_id) {
    if (cpk_id < 0 || cpk_id >= kMaxId) return false;
    std::lock_guard<std::mutex> lock(g_se_mu);
    return !se_lookup(sfx_dir(), cpk_id, g_se_sfx).empty() || !se_lookup(undub_folder(), cpk_id, g_se_undub).empty();
}

std::shared_ptr<CustomPcm> custom_sfx_open(int cpk_id) {
    const std::string path = custom_sfx_file(cpk_id);
    if (path.empty()) return nullptr;
    std::lock_guard<std::mutex> lock(g_mu);
    if (auto it = g_decoded.find(path); it != g_decoded.end()) return it->second;
    auto pcm = custom_audio_decode(path);
    if (!pcm) std::fprintf(stderr, "[audio] custom SFX: cannot decode %s; the game's sound plays\n", path.c_str());
    g_decoded[path] = pcm;
    return pcm;
}

void custom_sfx_preload() {
    static std::once_flag once;
    std::call_once(once, [] {
        if (sfx_dir().empty()) return;
        std::thread([] {
            // The IDs that have a file: se-<id>.<ext> names in the folder.
            std::vector<int> ids;
            if (DIR *d = ::opendir(sfx_dir().c_str())) {
                while (dirent *e = ::readdir(d)) {
                    const char *n = e->d_name;
                    if (n[0] == 's' && n[1] == 'e' && n[2] == '-' && n[3] >= '0' && n[3] <= '9') {
                        const int id = std::atoi(n + 3);
                        if (id < kMaxId && !custom_sfx_file(id).empty()) ids.push_back(id);
                    }
                }
                ::closedir(d);
            }
            int n = 0;
            for (const int id : ids) {
                auto pcm = custom_sfx_open(id);
                // One file at a time: each decode has its own thread; wait for it before starting the next.
                bool finished = false;
                while (pcm && (pcm->available(&finished), !finished))
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                n += pcm != nullptr;
            }
            if (n > 0) std::fprintf(stderr, "[audio] custom SFX: %d files from %s\n", n, sfx_dir().c_str());
        }).detach();
    });
}

namespace {

const std::string &voices_folder() {
    static const std::string &dir = *new std::string(custom_audio_folder("VALKYRIE_CUSTOM_VOICES", "custom-voices"));
    return dir;
}

// The switches are read every time (the settings pages change them while the game runs); the folder is found once.
const std::string &voice_dir() {
    static const std::string none;
    bool on = false;
    vp_settings_bool("audio.undubbed_voices", &on);
    if (!on) return none;
    static const std::string &dir = *new std::string([] {
        const std::string &d = voices_folder();
        std::fprintf(stderr, "[audio] undubbed voices: %s\n", d.empty() ? "no custom-voices folder found" : d.c_str());
        return d;
    }());
    return dir;
}

const std::string &undub_folder() {
    static const std::string &dir = *new std::string(custom_audio_folder("VALKYRIE_CUSTOM_UNDUB", "custom-undub"));
    return dir;
}

bool undub_on() {
    bool on = false;
    vp_settings_bool("audio.undub", &on);
    return on;
}

// Undub (the Japanese voice track, scripts/undub): the custom-undub folder when audio.undub is on, else "".
const std::string &undub_dir() {
    static const std::string none;
    if (!undub_on()) return none;
    static const std::string &dir = *new std::string([] {
        const std::string &d = undub_folder();
        std::fprintf(stderr, "[audio] undub: %s\n", d.empty() ? "no custom-undub folder found" : d.c_str());
        return d;
    }());
    return dir;
}

// vo-<id>.<ext> in a folder, looked up once per ID (each folder has its own cache: the switches change live).
std::string vo_lookup(const std::string &dir, int cpk_id, std::unordered_map<int, std::string> &known) {
    if (auto it = known.find(cpk_id); it != known.end()) return it->second;
    std::string found;
    for (const char *ext : {"wav", "flac", "ogg", "mp3", "WAV", "FLAC", "OGG", "MP3"}) {
        const std::string p = dir + "/vo-" + std::to_string(cpk_id) + "." + ext;
        if (custom_audio_is_file(p)) {
            found = p;
            break;
        }
    }
    known[cpk_id] = found;
    return found;
}

// Generated voices for unvoiced lines: the folder when audio.generated_voices is on (VALKYRIE_GENERATED_VOICES=1 / 0
// overrides the setting), else "".
const std::string &uvoice_dir() {
    static const std::string none;
    bool on = false;
    vp_settings_bool("audio.generated_voices", &on);
    static const char *env = std::getenv("VALKYRIE_GENERATED_VOICES");
    if (env != nullptr && *env != '\0') on = *env != '0';
    if (!on || undub_on()) return none;  // Undub wins: the Japanese track has no generated English lines
    static const std::string &dir = *new std::string([] {
        const std::string &d = voices_folder();
        std::fprintf(stderr, "[audio] generated voices: %s\n", d.empty() ? "no custom-voices folder found" : d.c_str());
        return d;
    }());
    return dir;
}

// aliases.tsv in the folder: "<line id>\t<line id of its file>" per line, for identical lines in several scenes.
const std::unordered_map<std::string, std::string> &uvoice_aliases() {
    static const auto &map = *new std::unordered_map<std::string, std::string>([] {
        std::unordered_map<std::string, std::string> m;
        if (voices_folder().empty()) return m;
        std::FILE *f = std::fopen((voices_folder() + "/aliases.tsv").c_str(), "r");
        if (f == nullptr) return m;
        char line[256];
        while (std::fgets(line, sizeof line, f) != nullptr) {
            std::string l(line);
            while (!l.empty() && (l.back() == '\n' || l.back() == '\r')) l.pop_back();
            const std::size_t tab = l.find('\t');
            if (tab != std::string::npos && tab > 0 && l[0] != '#') m[l.substr(0, tab)] = l.substr(tab + 1);
        }
        std::fclose(f);
        return m;
    }());
    return map;
}

// audio.generated_voices_quality (vp-settings.ini only, not in the game's menus): "high" (the default) plays the
// Chatterbox renders in custom-voices/chatterbox, "low" the F5-TTS renders in custom-voices itself
// (scripts/voicegen/synth.py --engine). A line missing from the chosen set plays from the other one.
bool uvoice_high_quality() {
    std::string q;
    vp_settings_string("audio.generated_voices_quality", &q);
    return q != "low";
}

std::string uvoice_lookup(const std::string &id) {
    const std::string &base = uvoice_dir();
    const std::string high = base + "/chatterbox";
    const bool hq = uvoice_high_quality();
    for (const std::string *dir : {hq ? &high : &base, hq ? &base : &high}) {
        for (const char *ext : {"wav", "flac", "ogg", "mp3", "WAV", "FLAC", "OGG", "MP3"}) {
            const std::string p = *dir + "/uv-" + id + "." + ext;
            if (custom_audio_is_file(p)) return p;
        }
    }
    return {};
}

}  // namespace

std::string custom_voice_file(int cpk_id) {
    if (cpk_id <= 0) return {};
    static std::mutex &mu = *new std::mutex;
    static auto &voices = *new std::unordered_map<int, std::string>;
    static auto &undub = *new std::unordered_map<int, std::string>;
    // A Custom Voice overrides Undub; Undub overrides the game's own line.
    const std::string &vd = voice_dir();
    const std::string &ud = undub_dir();
    std::lock_guard<std::mutex> lock(mu);
    if (!vd.empty()) {
        if (std::string p = vo_lookup(vd, cpk_id, voices); !p.empty()) return p;
    }
    if (!ud.empty()) return vo_lookup(ud, cpk_id, undub);
    return {};
}

std::shared_ptr<CustomPcm> custom_voice_open(int cpk_id) {
    const std::string path = custom_voice_file(cpk_id);
    if (path.empty()) return nullptr;
    // A line plays rarely more than once: decoded each time, not kept.
    auto pcm = custom_audio_decode(path);
    if (!pcm) std::fprintf(stderr, "[audio] voice file: cannot decode %s; the game's voice plays\n", path.c_str());
    return pcm;
}

std::string custom_uvoice_file(const std::string &line_id) {
    if (line_id.empty() || uvoice_dir().empty()) return {};
    static std::mutex &mu = *new std::mutex;
    static auto &known = *new std::unordered_map<std::string, std::string>;
    std::lock_guard<std::mutex> lock(mu);
    if (auto it = known.find(line_id); it != known.end()) return it->second;
    std::string found = uvoice_lookup(line_id);
    if (found.empty()) {
        const auto &aliases = uvoice_aliases();
        if (auto it = aliases.find(line_id); it != aliases.end()) found = uvoice_lookup(it->second);
    }
    known[line_id] = found;
    return found;
}

bool custom_uvoice_enabled() { return !uvoice_dir().empty(); }

bool custom_uvoice_possible() {
    static const char *env = std::getenv("VALKYRIE_GENERATED_VOICES");
    if (env != nullptr && *env == '0') return false;
    return !voices_folder().empty();
}

}  // namespace valkyrie::audio
