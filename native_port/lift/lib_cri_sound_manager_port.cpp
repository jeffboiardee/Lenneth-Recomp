#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <unordered_map>
#include <vector>

#include "native_port/audio/custom_ost.h"
#include "native_port/audio/custom_sfx.h"
#include "native_port/audio/sound_mixer.h"
#include "native_port/lift/cpk_archive.h"
#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of fine_lib::Lib_CRISoundManager, the game's sound manager, on a host mixer
// (native_port/audio/sound_mixer.cpp: clHCA decoder + SDL2 output) in place of CRI ADX2.
//
// Only the game-facing methods are ported. Every criAtomEx* call of the original is replaced by the
// matching mixer operation; no CRI code is lifted. The object keeps the original layout (singleton at
// vaddr 0xb1d6a0, 0x7a8 bytes) because lifted code inlines getInstance() and reads its fields:
//   +0x000  CriAtomExPlayerHn bgm[4]       -> host voice  0..3
//   +0x020  CriAtomExPlayerHn se[16]       -> host voices 4..19   (menu SE / voices, playSE)
//   +0x0a0  CriAtomExPlayerHn se_game[16]  -> host voices 20..35  (PSX game SE, playSEGame)
//   +0x120  int se_game_id[16]             (-1 after init)
//   +0x160  CriAtomExVoicePoolHn           (unused here)
//   +0x170  reservation[20], 0x48 bytes each (see update())
//   +0x7a0  bool psp_sound_ready           (set by CSoundDriver::HsdInitialize; makes update() drive the
//                                           PSP sound emulation: pspSasThread/pspAt3Thread/HsdDriveMusic)
// A player handle slot holds kHandleBase + voice instead of a CRI handle, so null checks still work.
//
// CRI semantics kept: status STOP=0 PREP=1 PLAYING=2 PLAYEND=3; "is playing" means PREP or PLAYING; playSE
// picks the first SE player that is STOP or PLAYEND; volumes/pans are computed with the original formulas.
// Deviations: stop() reports STOP at once instead of pumping criAtomEx_ExecuteMain; data buffers that
// the original hands to LazyFreeManager are freed at once (the mixer keeps its own copy).

int valkyrie_cpk_id_of_buffer(const void *buffer, std::size_t size);  // lib_cpk_manager_load_file_id_port.cpp
int valkyrie_cpk_id_of_hca(const void *buffer, std::size_t size);     // lib_cpk_manager_load_file_id_port.cpp

void valkyrie_uvoice_game_voice();

long valkyrie_movie_frames_since_end();  // lift/xp_movie_port.cpp
long valkyrie_movie_frames();            // lift/xp_movie_port.cpp: 60 Hz ticks presented

namespace {

constexpr unsigned long kSingleton = 0xb1d6a0;
constexpr unsigned long kSingletonGuard = 0xb1de48;
constexpr std::size_t kSingletonBytes = 0x7a8;
constexpr std::uint64_t kHandleBase = 0x5ca0000;
constexpr int kBgmVoice0 = 0;
constexpr int kSeVoice0 = 4;
constexpr int kSeGameVoice0 = 20;

// Callees of update() (game code, called through the function table).
constexpr unsigned long kCVPDataBaseSlotGot = 0xac0c98;  // GOT -> CVPDataBase::s_pInstance
constexpr unsigned long kCVPDataBaseCtor = 0x3215d8;
constexpr unsigned long kCVPDataBaseBytes = 0xa68;
constexpr unsigned long kCVPDataBaseCheckVoiceCol = 0x323230;
constexpr unsigned long kCpkManagerGot = 0xac5978;       // GOT -> Lib_CPKManager::getInstance()::singleton
constexpr unsigned long kCpkManagerGuardGot = 0xac3448;  // GOT -> its static-init guard
constexpr unsigned long kCpkManagerCtor = 0x302e60;
constexpr unsigned long kCpkManagerLoadFileID = 0x3033b8;
constexpr unsigned long kGetBinarySize = 0x3a5910;
constexpr unsigned long kLoadBinary = 0x3a5860;
constexpr unsigned long kCSoundDriverSlotGot = 0xac5c48;  // GOT -> CSoundDriver instance pointer
constexpr unsigned long kPspSasThread = 0x4c9e34;
constexpr unsigned long kPspAt3Thread = 0x4c96b0;
constexpr unsigned long kHsdDriveMusic = 0x4c79e0;

bool registered(unsigned long vaddr) {
    return lift_fn_table().count(vaddr) != 0;
}

void warn_once(unsigned long vaddr, const char *what) {
    static std::unordered_map<unsigned long, bool> seen;
    if (!seen[vaddr]) {
        seen[vaddr] = true;
        std::fprintf(stderr, "[audio] %s (vaddr 0x%lx) is not ported yet; skipped\n", what, vaddr);
    }
}

unsigned char *got_target(unsigned long got) {
    return reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(got), 0, 8));
}

template <class T>
T &field(void *self, std::size_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(self) + off);
}

// Host voice behind the player handle stored at self+off, or -1 for a null handle.
int voice_of(void *self, std::size_t off) {
    const std::uint64_t h = field<std::uint64_t>(self, off);
    if (h < kHandleBase || h >= kHandleBase + valkyrie::audio::kVoiceCount) return -1;
    return static_cast<int>(h - kHandleBase);
}

int status_at(void *self, std::size_t off) {
    const int v = voice_of(self, off);
    return v < 0 ? valkyrie::audio::kStop : valkyrie::audio::status(v);
}

bool is_playing_status(int s) {
    return s == valkyrie::audio::kPrep || s == valkyrie::audio::kPlaying;
}

float clamp01(float v) {
    return v > 1.0f ? 1.0f : (v < 0.0f ? 0.0f : v);
}

// CRI 3D pan angle from the game's 0..255 pan byte (0x80 = centre).
float pan_angle(int pan) {
    return static_cast<float>(static_cast<int>((static_cast<unsigned>(pan) & 0xff) * 180u >> 7) - 90);
}

void *cvp_database() {
    void **holder = reinterpret_cast<void **>(got_target(kCVPDataBaseSlotGot));
    if (*holder == nullptr) {
        void *obj = ::operator new(kCVPDataBaseBytes);
        lift_fcall(kCVPDataBaseCtor, obj);
        *holder = obj;
    }
    return *holder;
}

void check_voice_col(int a, int b, int c) {
    void *db = cvp_database();
    if (registered(kCVPDataBaseCheckVoiceCol)) {
        lift_fcall(kCVPDataBaseCheckVoiceCol, db, a, b, c);
    } else {
        warn_once(kCVPDataBaseCheckVoiceCol, "CVPDataBase::checkVoiceCol");
    }
}

// ---- object lifetime --------------------------------------------------------------------------------------

void *get_instance() {
    unsigned char *guard = &LIFT_DATA_AT(kSingletonGuard);
    unsigned char *self = &LIFT_DATA_AT(kSingleton);
    if ((guard[0] & 1) == 0) {
        std::memset(self, 0, kSingletonBytes);  // the constructor zero-fills every field
        guard[0] = 1;
    }
    return self;
}

void init(void *self) {
    for (int i = 0; i < 4; ++i) field<std::uint64_t>(self, i * 8) = kHandleBase + kBgmVoice0 + i;
    for (int i = 0; i < 16; ++i) field<std::uint64_t>(self, 0x20 + i * 8) = kHandleBase + kSeVoice0 + i;
    for (int i = 0; i < 16; ++i) {
        field<std::uint64_t>(self, 0xa0 + i * 8) = kHandleBase + kSeGameVoice0 + i;
        field<std::int32_t>(self, 0x120 + i * 4) = -1;
    }
}

void stop_se_all(void *self) {
    for (int i = 0; i < 16; ++i) {
        const int v = voice_of(self, 0x20 + i * 8);
        if (v >= 0 && valkyrie::audio::status(v) == valkyrie::audio::kPlaying) valkyrie::audio::stop(v);
    }
}

void release(void *self) {
    for (int i = 0; i < 4; ++i) {
        const int v = voice_of(self, i * 8);
        if (v >= 0) valkyrie::audio::stop(v);
    }
    stop_se_all(self);
    for (int i = 0; i < 36; ++i) {
        const int v = voice_of(self, i * 8);
        if (v >= 0) valkyrie::audio::stop(v);
        field<std::uint64_t>(self, i * 8) = 0;  // criAtomExPlayer_Destroy
    }
}

// ---- custom sound effects ---------------------------------------------------------------------------------

void *cpk_manager();

std::uint64_t fnv1a(const unsigned char *p, std::size_t n) {
    std::uint64_t h = 1469598103934665603ull;
    for (std::size_t i = 0; i < n; ++i) {
        h ^= p[i];
        h *= 1099511628211ull;
    }
    return h ^ n;
}

// A voice line's soundData.cpk ID for its undubbed file (audio/custom_sfx.h), or 0. voice_id: the game's voice
// number (-1: do not look). Story and event lines (Field::CFieldMessage::MessageMain_Voice -> PlayVoice -> PlaySE)
// reach play_se_game with voice number -1, so it looks them up by content as well (0).
int voice_line_id(const void *data, int size, int voice_id, int kind) {
    if (voice_id < 0) return 0;
    const int id = valkyrie_cpk_id_of_hca(data, static_cast<std::size_t>(size));
    static const bool trace = std::getenv("VALKYRIE_TRACE_VOICES") != nullptr;
    if (trace && !(kind < 0 && id >= 172 && id <= 378)) {  // not the system sound effects
        std::fprintf(stderr, "[audio] voice line: voice %d (kind %d), soundData %d, %d bytes%s\n", voice_id, kind, id, size,
                     id > 0 && !valkyrie::audio::custom_voice_file(id).empty() ? ", undubbed file" : "");
    }
    return id > 0 ? id : 0;
}

// The soundData.cpk ID of a sound the game hands over, by its bytes, for a custom sound effect file
// (audio/custom_sfx.h); 0 if it is not one of the covered IDs. The game's menu sounds also come from loose asset files
// (winData/SE001_hca.hca ...), which are byte-identical to their soundData.cpk copies, so content is the key.
// Covered: the system sound effects, IDs 172-378 (CCD::seNoToSoundCpkIdx = SE + 172).
int custom_sfx_id_of(const void *data, int size) {
    // Nothing to look up unless the folder has a file for one of the covered IDs (checked once).
    static const bool any = [] {
        for (int id = 172; id <= 378; ++id)
            if (valkyrie::audio::custom_sfx_possible(id)) return true;
        return false;
    }();
    if (!any || data == nullptr || size <= 0) return 0;
    static std::mutex mu;
    static std::unordered_map<std::uint64_t, int> by_hash;
    static bool built = false;
    std::lock_guard<std::mutex> lock(mu);
    if (!built) {
        auto *archive = *reinterpret_cast<valkyrie::cpk::Archive **>(cpk_manager());  // slot 0: soundData.cpk
        if (archive == nullptr) return 0;  // not bound yet: try again on the next sound
        for (std::uint32_t id = 172; id <= 378; ++id) {
            if (const valkyrie::cpk::Entry *e = archive->find_by_id(id)) {
                const std::vector<unsigned char> bytes = archive->read(*e);
                if (!bytes.empty()) by_hash.emplace(fnv1a(bytes.data(), bytes.size()), static_cast<int>(id));
            }
        }
        built = true;
    }
    const auto it = by_hash.find(fnv1a(static_cast<const unsigned char *>(data), static_cast<std::size_t>(size)));
    return it != by_hash.end() ? it->second : 0;
}

// ---- BGM --------------------------------------------------------------------------------------------------

// Music that would cut in at full volume after a quiet stretch fades in over 3 s instead: started within 2 s of a
// movie's end, or on a slot the game held at volume 0 for 10 s or more. The new game's opening plays a silent
// placeholder (soundData 100 at volume 0) under the church and transformation scene, then starts the opening theme
// (track 42) at full volume. A battle's music after the field music's short fade-out is not affected.
constexpr long kMovieFadeWindow = 120;
constexpr long kSilentForFade = 600;
constexpr int kMovieFadeInMs = 3000;
long g_bgm_silent_since[4] = {-1, -1, -1, -1};  // valkyrie_movie_frames() since the slot's volume has been 0

int g_bgm_cpk_override = -1;  // the next playBGM's soundData ID, for a buffer that is not the game's (valkyrie_play_bgm_track)

int play_bgm(void *self, int slot, void *data, int size, int pan, float volume) {
    if (static_cast<unsigned>(slot) > 3) return slot;
    const int v = voice_of(self, slot * 8);
    if (v < 0) return slot;
    valkyrie::audio::stop(v);
    valkyrie::audio::set_pause(v, false);
    // Which Sound Mode track this is (by the soundData.cpk ID the buffer was loaded from), for a custom soundtrack.
    const int cpk_id = g_bgm_cpk_override >= 0 ? g_bgm_cpk_override : valkyrie_cpk_id_of_buffer(data, static_cast<std::size_t>(size));
    g_bgm_cpk_override = -1;
    const int track = valkyrie::audio::custom_ost_track_of_cpk_id(cpk_id);
    static const bool trace = std::getenv("VALKYRIE_TRACE_BGM") != nullptr;
    if (trace) std::fprintf(stderr, "[audio] playBGM slot %d: %d bytes, soundData id %d, track %d\n", slot, size, cpk_id, track);
    valkyrie::audio::play(v, data, static_cast<std::size_t>(size), clamp01(volume * 0x1p-15f), pan_angle(pan), track);
    // Music starting as a movie ends (e.g. the church after the opening's transformation movie) would cut in at full
    // volume: it fades in over 3 s instead.
    const long since_movie = valkyrie_movie_frames_since_end();
    const long silent_since = g_bgm_silent_since[slot];
    const long silent = silent_since >= 0 ? valkyrie_movie_frames() - silent_since : 0;
    g_bgm_silent_since[slot] = -1;
    const bool fade = (since_movie >= 0 && since_movie <= kMovieFadeWindow) || silent >= kSilentForFade;
    if (trace)
        std::fprintf(stderr, "[audio] playBGM slot %d: %ld ticks after a movie, %ld ticks silent%s\n", slot,
                     since_movie, silent, fade ? ": fades in" : "");
    if (fade) valkyrie::audio::fade_in_now(v, kMovieFadeInMs);
    return slot;
}

void stop_bgm(void *self, int slot) {
    if (static_cast<unsigned>(slot) > 3) return;
    const int v = voice_of(self, slot * 8);
    if (v >= 0) valkyrie::audio::stop(v);
}

void pause_bgm(void *self, int slot, int pause) {
    if (static_cast<unsigned>(slot) > 3) return;
    const int v = voice_of(self, slot * 8);
    if (v < 0) return;
    const bool paused = valkyrie::audio::is_paused(v);
    if (pause == 1) {
        if (!paused) valkyrie::audio::set_pause(v, true);
    } else if (paused) {
        valkyrie::audio::set_pause(v, false);
    }
}

bool is_play_bgm_any(void *self) {
    bool any = false;
    for (int i = 0; i < 4; ++i) any = is_playing_status(status_at(self, i * 8)) || any;
    return any;
}

bool is_play_bgm(void *self, int slot) {
    if (static_cast<unsigned>(slot) > 3) return false;
    return is_playing_status(status_at(self, slot * 8));
}

bool bgm_trace() {
    static const bool on = std::getenv("VALKYRIE_TRACE_BGM") != nullptr;
    return on;
}

void change_bgm_volume(void *self, int slot, int a, int b) {
    if (bgm_trace()) std::fprintf(stderr, "[audio] changeBGMVolume slot %d: %d %d\n", slot, a, b);
    if (static_cast<unsigned>(slot) > 3) return;
    if (status_at(self, slot * 8) != valkyrie::audio::kPlaying) return;
    if (a + b > 0) g_bgm_silent_since[slot] = -1;
    else if (g_bgm_silent_since[slot] < 0) g_bgm_silent_since[slot] = valkyrie_movie_frames();
    const float vol = std::fmin(static_cast<float>(a + b) * 0x1p-15f * 2.0f, 1.0f);
    valkyrie::audio::set_volume(voice_of(self, slot * 8), std::fmax(vol, 0.0f) * 0.5f);
}

void set_fade_in(void *self, int slot, int ms) {
    if (bgm_trace()) std::fprintf(stderr, "[audio] setFadeIn slot %d: %d ms\n", slot, ms);
    if (static_cast<unsigned>(slot) <= 3) valkyrie::audio::set_fade_in_ms(voice_of(self, slot * 8), ms);
}

void set_fade_out(void *self, int slot, int ms) {
    if (bgm_trace()) std::fprintf(stderr, "[audio] setFadeOut slot %d: %d ms\n", slot, ms);
    if (static_cast<unsigned>(slot) <= 3) valkyrie::audio::set_fade_out_ms(voice_of(self, slot * 8), ms);
}

void add_fade(void *self, int slot, void *, void *, int) {
    if (bgm_trace()) std::fprintf(stderr, "[audio] addFade slot %d\n", slot);
    if (static_cast<unsigned>(slot) <= 3) valkyrie::audio::set_fader(voice_of(self, slot * 8), true);
}

void del_fade(void *self, int slot) {
    if (bgm_trace()) std::fprintf(stderr, "[audio] delFade slot %d\n", slot);
    if (static_cast<unsigned>(slot) <= 3) valkyrie::audio::set_fader(voice_of(self, slot * 8), false);
}

void set_loop_count(void *self, int slot, int count) {
    if (static_cast<unsigned>(slot) <= 3) valkyrie::audio::set_loop_limit(voice_of(self, slot * 8), count);
}

std::int64_t get_playing_bgm_time(void *self, int slot) {
    if (static_cast<unsigned>(slot) > 3) return 0;
    return valkyrie::audio::time_ms(voice_of(self, slot * 8));
}

// ---- menu SE / voices -------------------------------------------------------------------------------------

// A menu sound that should follow the BGM volume setting instead of SE (valkyrie_sound_next_follows_bgm): its size in
// bytes, or 0. The original plays every reserved menu sound at the SE setting, the New Game jingle included.
int g_follow_bgm_size = 0;

// CVPDataBase (the singleton behind the pointer at 0xac0c98) +0x4: the BGM volume setting, 0..100; -1 if not created.
int bgm_setting() {
    std::uint64_t slot = 0;
    std::memcpy(&slot, &LIFT_DATA_AT(0xac0c98UL), sizeof slot);
    const auto *db = slot != 0 ? *reinterpret_cast<const unsigned char *const *>(slot) : nullptr;
    if (db == nullptr) return -1;
    std::int32_t bgm;
    std::memcpy(&bgm, db + 0x4, sizeof bgm);
    return bgm;
}

int play_se(void *self, void *data, int size, int param, float volume) {
    if (g_follow_bgm_size != 0 && size == g_follow_bgm_size) {
        g_follow_bgm_size = 0;
        if (const int bgm = bgm_setting(); bgm >= 0) {
            if (std::getenv("VALKYRIE_TRACE_AUDIO") != nullptr)
                std::fprintf(stderr, "[audio] SE of %d bytes at the BGM setting %d (SE setting gave %.2f)\n", size, bgm,
                             volume);
            volume = static_cast<float>(bgm) / 100.0f;
        }
    }
    static const bool trace = std::getenv("VALKYRIE_AUDIO_TRACE") != nullptr;  // logs each menu SE
    static const bool trace_se = std::getenv("VALKYRIE_TRACE_SE") != nullptr;
    if (trace || trace_se)
        std::fprintf(stderr, "[audio] playSE %d bytes, soundData id %d, param %d, volume %.2f\n", size,
                     custom_sfx_id_of(data, size), param, volume);
    int slot = -1;
    for (int i = 0; i < 16; ++i) {
        const int s = status_at(self, 0x20 + i * 8);
        if (s == valkyrie::audio::kStop || s == valkyrie::audio::kPlayEnd) {
            slot = i;
            break;
        }
    }
    if (slot < 0) return -1;
    // param: bits 0-7 pan, bits 8-15 level (0..127). The original scales the level by
    // (rsin(0x203) + rcos(0x203)) / 4096 (xpLibgte fixed point, about sqrt(2)).
    const int level = static_cast<int>(((static_cast<unsigned>(param) << 4) & 0xff000u) / 127u);
    const double angle = 0x203 * 2.0 * 3.14159265358979 / 4096.0;
    const int s = static_cast<int>(std::lround(std::sin(angle) * 4096.0)) * level / 4096;
    const int c = static_cast<int>(std::lround(std::cos(angle) * 4096.0)) * level / 4096;
    const float vol = clamp01(static_cast<float>(c + s) * 0x1p-13f * 2.0f * volume);
    // Menu sounds and the Voice Collection's lines (kind -1: voice number unknown).
    valkyrie::audio::play(voice_of(self, 0x20 + slot * 8), data, static_cast<std::size_t>(size), vol, pan_angle(param), 0,
                          custom_sfx_id_of(data, size), voice_line_id(data, size, 0, -1));
    return slot;
}

bool is_play_se(void *self, int slot) {
    if (static_cast<unsigned>(slot) > 15) return false;
    return is_playing_status(status_at(self, 0x20 + slot * 8));
}

bool is_play_se_any(void *self) {
    bool any = false;
    for (int i = 0; i < 16; ++i) any = is_playing_status(status_at(self, 0x20 + i * 8)) || any;
    return any;
}

// ---- PSX game SE (pspSas emulation) -----------------------------------------------------------------------

int play_se_game(void *self, void *data, int size, int /*unused*/, int slot, float volume, int voice_id, int kind) {
    if (voice_id >= 0) valkyrie_uvoice_game_voice();  // a generated line gives way (unvoiced_voice_port.cpp)
    if (kind == 0) {
        check_voice_col(-1, voice_id, -1);
    } else {
        check_voice_col(-1, -1, voice_id);
    }
    if (static_cast<unsigned>(slot) > 15) return slot;
    static const bool trace_se = std::getenv("VALKYRIE_TRACE_SE") != nullptr;
    if (trace_se)
        std::fprintf(stderr, "[audio] playSEGame slot %d: soundData id %d, %d bytes, voice %d kind %d\n", slot,
                     valkyrie_cpk_id_of_buffer(data, static_cast<std::size_t>(size)), size, voice_id, kind);
    valkyrie::audio::play(voice_of(self, 0xa0 + slot * 8), data, static_cast<std::size_t>(size), volume, 0.0f, 0,
                          custom_sfx_id_of(data, size), voice_line_id(data, size, voice_id < 0 ? 0 : voice_id, kind));
    field<std::int32_t>(self, 0x120 + slot * 4) = slot;
    return slot;
}

int se_game_index(void *self, int id) {
    for (int i = 0; i < 16; ++i) {
        if (field<std::int32_t>(self, 0x120 + i * 4) == id) return i;
    }
    return -1;
}

bool is_play_se_game(void *self, int id) {
    const int i = se_game_index(self, id);
    return i >= 0 && is_playing_status(status_at(self, 0xa0 + i * 8));
}

void stop_se_game(void *self, int id) {
    const int i = se_game_index(self, id);
    if (i >= 0) valkyrie::audio::stop(voice_of(self, 0xa0 + i * 8));
}

void change_se_game_volume(void *self, int slot, int a, int b, int, int) {
    if (static_cast<unsigned>(slot) > 15) return;
    const float vol = std::fmin(static_cast<float>(a + b) * 0x1p-13f * 2.0f, 1.0f);
    valkyrie::audio::set_volume(voice_of(self, 0xa0 + slot * 8), std::fmax(vol, 0.0f));
}

void change_se_game_pan(void *self, int slot, int pan) {
    if (static_cast<unsigned>(slot) > 15) return;
    valkyrie::audio::set_pan(voice_of(self, 0xa0 + slot * 8), pan_angle(pan));
}

// ---- reservations (menu SE / voice requests, played from update()) ----------------------------------------
// Slot i at self + 0x170 + i*0x48 (offsets below are from the slot base, i.e. original offset - 0x170):
//   +0x00 u8 pending  +0x04 int se slot  +0x08 int type  +0x0c int id  +0x10 void* cpk data
//   +0x18 int playing  +0x1c int play param  +0x20 int fallback size  +0x28 std::string file
//   +0x40 void* file data

unsigned char *reservation(void *self, int i) {
    return static_cast<unsigned char *>(self) + 0x170 + static_cast<std::size_t>(i) * 0x48;
}

unsigned char *find_free_reservation(void *self) {
    for (int i = 0; i < 20; ++i) {
        unsigned char *r = reservation(self, i);
        if (field<std::int32_t>(r, 0x18) == 0 && r[0] == 0) return r;
    }
    return nullptr;
}

void set_reservation_id(void *self, int type, int id, int param) {
    unsigned char *r = find_free_reservation(self);
    if (!r) return;
    field<std::int32_t>(r, 0x08) = type;
    field<std::int32_t>(r, 0x0c) = id;
    r[0] = 1;
    field<std::int32_t>(r, 0x1c) = param;
    lift_string_assign(reinterpret_cast<lift_string *>(r + 0x28), "", 0);
}

unsigned char *set_reservation_file_common(void *self, int type, const lift_string *file, int param) {
    unsigned char *r = find_free_reservation(self);
    if (!r) return nullptr;
    r[0] = 1;
    field<std::int32_t>(r, 0x08) = type;
    field<std::int32_t>(r, 0x0c) = 0;
    field<std::int32_t>(r, 0x1c) = param;
    if (reinterpret_cast<const unsigned char *>(file) != r + 0x28) {
        std::size_t len = 0;
        const unsigned char *text = lift_string_data(file, &len);
        lift_string_assign(reinterpret_cast<lift_string *>(r + 0x28), reinterpret_cast<const char *>(text), len);
    }
    return r;
}

void set_reservation_file(void *self, int type, const lift_string *file, int param) {
    set_reservation_file_common(self, type, file, param);
}

void set_reservation_file_size(void *self, int type, const lift_string *file, int param, int size) {
    if (unsigned char *r = set_reservation_file_common(self, type, file, param)) field<std::int32_t>(r, 0x20) = size;
}

// LazyFreeManager stand-in: the mixer copied the data, so it can go at once.
void free_slot_pointer(unsigned char *r, std::size_t off) {
    void *&p = field<void *>(r, off);
    std::free(p);
    p = nullptr;
}

void clear_reservation_slot(unsigned char *r) {
    r[0] = 0;
    field<std::uint64_t>(r, 0x04) = 0;  // se slot and type
    field<std::int32_t>(r, 0x0c) = 0;
    field<std::uint64_t>(r, 0x18) = 0;  // playing and param
    free_slot_pointer(r, 0x10);
}

void clear_reservation_index(void *self, int i) {
    clear_reservation_slot(reservation(self, i));
}

void clear_reservation_all(void *self) {
    for (int i = 0; i < 20; ++i) {
        unsigned char *r = reservation(self, i);
        r[0] = 0;
        field<std::uint64_t>(r, 0x04) = 0;  // se slot and type
        field<std::int32_t>(r, 0x0c) = 0;
        free_slot_pointer(r, 0x10);
        field<std::uint64_t>(r, 0x18) = 0;
    }
}

void *cpk_manager() {
    unsigned char *guard = got_target(kCpkManagerGuardGot);
    unsigned char *mgr = got_target(kCpkManagerGot);
    if ((guard[0] & 1) == 0) {
        lift_fcall(kCpkManagerCtor, mgr);
        guard[0] = 1;
    }
    return mgr;
}

int load_sound_cpk(unsigned char *r, int file_id) {
    return static_cast<int>(lift_fcall(kCpkManagerLoadFileID, cpk_manager(), 0, file_id, &field<void *>(r, 0x10)));
}

// Types 3/4: a loose file named by the std::string, read with _getBinarySize/_loadBinary.
int load_named_file(unsigned char *r) {
    free_slot_pointer(r, 0x40);
    std::size_t len = 0;
    const char *name = reinterpret_cast<const char *>(lift_string_data(reinterpret_cast<lift_string *>(r + 0x28), &len));
    if (!registered(kGetBinarySize) || !registered(kLoadBinary)) {
        warn_once(kGetBinarySize, "_getBinarySize/_loadBinary (named sound file)");
        return 0;
    }
    int size = static_cast<int>(lift_fcall(kGetBinarySize, name, 1));
    if (size == -1) size = field<std::int32_t>(r, 0x20);
    void *buf = std::malloc(static_cast<std::size_t>(size));
    field<void *>(r, 0x40) = buf;
    lift_fcall(kLoadBinary, buf, name, 1);
    return size;
}

void start_reservation(void *self, unsigned char *r) {
    const int type = field<std::int32_t>(r, 0x08);
    void *db = nullptr;
    void *data = nullptr;
    int size = 0;
    float volume = 1.0f;
    if (type == 1) {
        const int idx = field<std::int32_t>(r, 0x0c) + 0xac;  // CCD::seNoToSoundCpkIdx
        size = load_sound_cpk(r, idx);
        data = field<void *>(r, 0x10);
        db = cvp_database();
        volume = static_cast<float>(field<std::int32_t>(db, 0x8)) / 100.0f;  // GetConfigEnvSeVal
    } else if (type == 2) {
        check_voice_col(field<std::int32_t>(r, 0x0c) - 0x17b, -1, -1);  // CCD::soundCpkIdxToVoiceNo
        size = load_sound_cpk(r, field<std::int32_t>(r, 0x0c));
        data = field<void *>(r, 0x10);
        db = cvp_database();
        volume = static_cast<float>(field<std::int32_t>(db, 0xc)) / 100.0f;  // voice volume setting
    } else if (type == 3 || type == 4) {
        size = load_named_file(r);
        data = field<void *>(r, 0x40);
        db = cvp_database();
        volume = static_cast<float>(field<std::int32_t>(db, 0x8)) / 100.0f;
    } else {
        return;
    }
    field<std::int32_t>(r, 0x04) = play_se(get_instance(), data, size, field<std::int32_t>(r, 0x1c), volume);
    field<std::int32_t>(r, 0x18) = 1;
    field<std::int32_t>(r, 0x0c) = 0;
    (void)self;
}

// Debug hooks (host only, off by default): exercise the ported API before the game's own callers are lifted.
// Frames count update() calls from the first one where soundData.cpk (CPK manager slot 0) is bound.
//   VALKYRIE_AUDIO_TEST_BGM=<soundData.cpk file id>[,<frame>]  plays that file as BGM slot 0 via
//                                                    Lib_CRISoundManager_playBGM at frame 1 (or the given frame)
//   VALKYRIE_AUDIO_TEST_SE=<se no>[,<frame>...]      queues set_reservation_sound_data(1, se, 0x7f40) (menu SE
//                                                    path: update() -> loadFileID -> playSE) at frame 1 or at each
//                                                    listed frame
void run_test_hooks(void *self) {
    const char *bgm = std::getenv("VALKYRIE_AUDIO_TEST_BGM");
    const char *se = std::getenv("VALKYRIE_AUDIO_TEST_SE");
    if (!bgm && !se) return;
    static int frame = 0;
    if (frame == 0 && *reinterpret_cast<void **>(cpk_manager()) == nullptr) return;  // soundData.cpk not bound yet
    ++frame;
    const char *bgm_frame = bgm ? std::strchr(bgm, ',') : nullptr;
    if (bgm && frame == (bgm_frame ? std::atoi(bgm_frame + 1) : 1)) {
        void *data = nullptr;
        const int id = std::atoi(bgm);
        const int size = static_cast<int>(lift_fcall(kCpkManagerLoadFileID, cpk_manager(), 0, id, &data));
        std::fprintf(stderr, "[audio] test BGM: soundData id %d, %d bytes\n", id, size);
        // Call shape of pspAt3Thread: slot 0, centre pan (0x40), volume 0x8000 (1.0 after the 2^-15 scale).
        reinterpret_cast<int (*)(int, void *, int, int, float)>(lift_resolve(0x2f7874))(0, data, size, 0x40, 32768.0f);
        std::free(data);
    }
    if (se) {
        const int se_no = std::atoi(se);
        const char *frames = std::strchr(se, ',');
        bool fire = frames == nullptr && frame == 1;
        while (frames != nullptr && !fire) {
            fire = std::atoi(frames + 1) == frame;
            frames = std::strchr(frames + 1, ',');
        }
        if (fire) {
            std::fprintf(stderr, "[audio] test SE: se no %d at frame %d\n", se_no, frame);
            lift_fcall(0x300cdc, self, 1, se_no, 0x7f40);
        }
    }
}

void update(void *self) {
    run_test_hooks(self);
    if (field<std::uint8_t>(self, 0x7a0) != 0) {
        // PSP sound emulation (game code, not CRI); enabled by CSoundDriver::HsdInitialize (generated/0x5c6e6c.c).
        lift_fcall(kPspSasThread, 0, nullptr);
        lift_fcall(kPspAt3Thread, 0, nullptr);
        if (*reinterpret_cast<void **>(got_target(kCSoundDriverSlotGot)) != nullptr) {
            lift_fcall(kHsdDriveMusic, *reinterpret_cast<void **>(got_target(kCSoundDriverSlotGot)));
        }
    }
    for (int i = 0; i < 20; ++i) {
        unsigned char *r = reservation(self, i);
        if (r[0] != 0) {
            r[0] = 0;
            start_reservation(self, r);
        }
        if (field<std::int32_t>(r, 0x18) != 1) continue;
        const int type = field<std::int32_t>(r, 0x08);
        if (type < 1 || type > 4) continue;
        const int slot = field<std::int32_t>(r, 0x04);
        if (static_cast<unsigned>(slot) <= 15 && is_playing_status(status_at(self, 0x20 + slot * 8))) continue;
        clear_reservation_slot(r);
        if (type >= 3) free_slot_pointer(r, 0x40);
    }
    valkyrie::audio::tick();  // criAtomEx_ExecuteMain
}

// ---- C wrappers (Lib_CRISoundManager_* / Lib_SCRISoundManager_*) -------------------------------------------

int c_play_bgm(int slot, void *data, int size, int pan, float volume) {
    return play_bgm(get_instance(), slot, data, size, pan, volume);
}
bool c_is_play_bgm() { return is_play_bgm_any(get_instance()); }
bool c_is_play_se_game(int id) { return is_play_se_game(get_instance(), id); }
int c_play_se_game(void *data, int size, int a, int slot, float volume, int voice_id, int kind) {
    return play_se_game(get_instance(), data, size, a, slot, volume, voice_id, kind);
}
void c_stop_bgm(int slot) { stop_bgm(get_instance(), slot); }
void c_pause_bgm(int slot, int pause) { pause_bgm(get_instance(), slot, pause); }
void c_stop_se_game(int id) { stop_se_game(get_instance(), id); }
void c_change_se_game_volume(int slot, int a, int b, int c, int d) { change_se_game_volume(get_instance(), slot, a, b, c, d); }
void c_change_se_game_pan(int slot, int pan) { change_se_game_pan(get_instance(), slot, pan); }
void c_change_bgm_volume(int slot, int a, int b) { change_bgm_volume(get_instance(), slot, a, b); }

// criAtomExPlayer_CalculateWorkSizeForFader (ELF 0x66487c, CRIWARE: not lifted). Callers malloc this much and hand it
// to Lib_CRISoundManager::addFade, whose port ignores the buffer (the host mixer fades by itself).
static long cri_fader_work_size(...) { return 64; }
static lift_fn_register lift_reg_cri_fader_work_size(0x66487cUL, reinterpret_cast<void *>(&cri_fader_work_size));

// criAtomExPlayer_GetStatus / criAtomExPlayer_Stop (ELF 0x6664f0 / 0x668854, CRIWARE: not lifted). Menu code
// (CMenuLibSound::changePlayState) calls them directly on the BGM player handle the sound manager holds; the handles
// here are host voices (kHandleBase + voice), whose status numbering matches CRI's (stop, prep, playing, end, error).
long cri_player_get_status(std::uint64_t handle) {
    if (handle < kHandleBase || handle >= kHandleBase + valkyrie::audio::kVoiceCount) return valkyrie::audio::kStop;
    return valkyrie::audio::status(static_cast<int>(handle - kHandleBase));
}
long cri_player_stop(std::uint64_t handle) {
    if (handle >= kHandleBase && handle < kHandleBase + valkyrie::audio::kVoiceCount)
        valkyrie::audio::stop(static_cast<int>(handle - kHandleBase));
    return 0;
}
static lift_fn_register lift_reg_cri_player_get_status(0x6664f0UL, reinterpret_cast<void *>(&cri_player_get_status));
static lift_fn_register lift_reg_cri_player_stop(0x668854UL, reinterpret_cast<void *>(&cri_player_stop));

#define REG(vaddr, fn) static lift_fn_register lift_reg_##fn(vaddr##UL, reinterpret_cast<void *>(&fn))
REG(0x2e09e4, get_instance);
REG(0x2fedc8, init);
REG(0x2ff154, release);
REG(0x2ff614, update);
REG(0x3002fc, play_bgm);
REG(0x2ff3a0, stop_bgm);
REG(0x300418, pause_bgm);
REG(0x300618, is_play_bgm_any);
REG(0x300694, is_play_bgm);
REG(0x300b60, change_bgm_volume);
REG(0x3004ac, set_fade_in);
REG(0x3004c4, set_fade_out);
REG(0x30048c, add_fade);
REG(0x3004dc, del_fade);
REG(0x3004f0, set_loop_count);
REG(0x3002e4, get_playing_bgm_time);
REG(0x2ffe70, play_se);
REG(0x300228, is_play_se);
REG(0x3006c8, is_play_se_any);
REG(0x2ff400, stop_se_all);
REG(0x300508, play_se_game);
REG(0x300868, is_play_se_game);
REG(0x3009d8, stop_se_game);
REG(0x300bfc, change_se_game_volume);
REG(0x300c74, change_se_game_pan);
REG(0x300cdc, set_reservation_id);
REG(0x300d40, set_reservation_file);
REG(0x300dc0, set_reservation_file_size);
REG(0x300260, clear_reservation_index);
REG(0x300e50, clear_reservation_all);
REG(0x2f7874, c_play_bgm);
REG(0x2f78c8, c_is_play_bgm);
REG(0x2f78dc, c_is_play_se_game);
REG(0x2f7900, c_play_se_game);
REG(0x2f796c, c_stop_bgm);
REG(0x2f7990, c_pause_bgm);
REG(0x2f79bc, c_stop_se_game);
REG(0x2f79e0, c_change_se_game_volume);
REG(0x2f7a34, c_change_se_game_pan);
REG(0x2f7a60, c_change_bgm_volume);
#undef REG

}  // namespace

// The next menu SE of `size` bytes plays at the BGM volume setting (src: lift/cmenu_manager_port.cpp, the New Game
// jingle, which players hear as music).
void valkyrie_sound_next_follows_bgm(int size) { g_follow_bgm_size = size; }

// Starts a Sound Mode track (1-based) on BGM slot 0 at the BGM volume setting, as playBGM does (custom soundtrack
// included): for the Instant Victory safety net, which ends a stalled battle without the victory task that would start
// the victory song (track 33). False when the track cannot be read.
bool valkyrie_play_bgm_track(int track) {
    if (track <= 0 || track > 75) return false;
    std::int32_t cpk_id;
    std::memcpy(&cpk_id, &LIFT_DATA_AT(0xaccd68UL + static_cast<unsigned long>(track - 1) * 12), sizeof cpk_id);
    auto *archive = *reinterpret_cast<valkyrie::cpk::Archive **>(cpk_manager());  // slot 0: soundData.cpk
    if (archive == nullptr || cpk_id < 0) return false;
    const valkyrie::cpk::Entry *e = archive->find_by_id(static_cast<std::uint32_t>(cpk_id));
    if (e == nullptr) return false;
    std::vector<unsigned char> bytes = archive->read(*e);
    if (bytes.empty()) return false;
    const int bgm = bgm_setting();
    // playBGM's volume is 0..32768-ish (x 2^-15); the game's music runs at about 0.71 of full at the setting's 100.
    const float volume = 0.71f * static_cast<float>(bgm >= 0 ? bgm : 50) / 100.0f * 32768.0f;
    void *self = get_instance();
    g_bgm_cpk_override = cpk_id;  // so a custom soundtrack file for the track plays, as for the game's own buffers
    play_bgm(self, 0, bytes.data(), static_cast<int>(bytes.size()), 0x40, volume);  // centred; the mixer copies the data
    std::fprintf(stderr, "[audio] track %d (soundData %d) started directly\n", track, cpk_id);
    return true;
}
