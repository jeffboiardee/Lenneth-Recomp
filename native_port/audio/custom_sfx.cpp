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

const std::string &sfx_dir() {
    static const std::string &dir = *new std::string(custom_audio_folder("VALKYRIE_CUSTOM_SFX", "custom-sfx"));
    return dir;
}

// Never destroyed: the preload thread may still be decoding when the process exits.
std::mutex &g_mu = *new std::mutex;
auto &g_decoded = *new std::unordered_map<int, std::shared_ptr<CustomPcm>>;  // by soundData ID; null = failed

}  // namespace

std::string custom_sfx_file(int cpk_id) {
    if (cpk_id < 0 || cpk_id >= kMaxId || sfx_dir().empty()) return {};
    // Looked up once per ID: the game plays the same few sounds over and over.
    static std::mutex &mu = *new std::mutex;
    static auto &known = *new std::unordered_map<int, std::string>;
    std::lock_guard<std::mutex> lock(mu);
    if (auto it = known.find(cpk_id); it != known.end()) return it->second;
    std::string found;
    for (const char *ext : {"wav", "flac", "ogg", "mp3", "WAV", "FLAC", "OGG", "MP3"}) {
        const std::string p = sfx_dir() + "/se-" + std::to_string(cpk_id) + "." + ext;
        if (custom_audio_is_file(p)) {
            found = p;
            break;
        }
    }
    known[cpk_id] = found;
    return found;
}

std::shared_ptr<CustomPcm> custom_sfx_open(int cpk_id) {
    const std::string path = custom_sfx_file(cpk_id);
    if (path.empty()) return nullptr;
    std::lock_guard<std::mutex> lock(g_mu);
    if (auto it = g_decoded.find(cpk_id); it != g_decoded.end()) return it->second;
    auto pcm = custom_audio_decode(path);
    if (!pcm) std::fprintf(stderr, "[audio] custom SFX: cannot decode %s; the game's sound plays\n", path.c_str());
    g_decoded[cpk_id] = pcm;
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

// The switch is read every time (the camp settings page changes it while the game runs); the folder is found once.
const std::string &voice_dir() {
    static const std::string none;
    bool on = false;
    vp_settings_bool("audio.undubbed_voices", &on);
    if (!on) return none;
    static const std::string &dir = *new std::string([] {
        std::string d = custom_audio_folder("VALKYRIE_CUSTOM_VOICES", "custom-voices");
        std::fprintf(stderr, "[audio] undubbed voices: %s\n", d.empty() ? "no custom-voices folder found" : d.c_str());
        return d;
    }());
    return dir;
}

}  // namespace

std::string custom_voice_file(int cpk_id) {
    if (cpk_id < 0 || voice_dir().empty()) return {};
    static std::mutex &mu = *new std::mutex;
    static auto &known = *new std::unordered_map<int, std::string>;
    std::lock_guard<std::mutex> lock(mu);
    if (auto it = known.find(cpk_id); it != known.end()) return it->second;
    std::string found;
    for (const char *ext : {"wav", "flac", "ogg", "mp3", "WAV", "FLAC", "OGG", "MP3"}) {
        const std::string p = voice_dir() + "/vo-" + std::to_string(cpk_id) + "." + ext;
        if (custom_audio_is_file(p)) {
            found = p;
            break;
        }
    }
    known[cpk_id] = found;
    return found;
}

std::shared_ptr<CustomPcm> custom_voice_open(int cpk_id) {
    const std::string path = custom_voice_file(cpk_id);
    if (path.empty()) return nullptr;
    // A line plays rarely more than once: decoded each time, not kept.
    auto pcm = custom_audio_decode(path);
    if (!pcm) std::fprintf(stderr, "[audio] undubbed voice: cannot decode %s; the game's voice plays\n", path.c_str());
    return pcm;
}

}  // namespace valkyrie::audio
