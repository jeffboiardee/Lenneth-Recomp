// vp-settings.ini in the game (src/vp_settings.h): the Settings screen's options and the Extras toggles.
//
// Options live in CVPDataBase (s_pInstance 0xb23d48) as seven ints, which CVPSystemData::Save / Load (ELF 0x324648 /
// 0x324e28) copy to and from the system save (VP_SYSTEMDATA) and CMenuOptionEnv (ctor ELF 0x33781c, update 0x3381d8,
// updateConfig 0x3380c0) edits through a copy at menu +0x278:
//   +0x04 BGM vol.  +0x08 SE vol.  +0x0c Voice vol. (0-100, default 50)
//   +0x10 Gamepad: 0 Simple, 1 Classic ("Reverse Confirm/Cancel Buttons")
//   +0x14 Face display (default on)   +0x18 Auto-battle (default off)
//   +0x1c Text speed: 0 Instant, 1 Fast, 2 Normal (default), 3 Slow
// (defaults: CMenuOptionEnv::setDefault, the 50 / 50 / 50 / 0 table at ELF 0x8ddf60, then 1, 0, 2.)
//
// Extras are the cheat flags in the system save (CVPSystemData::StSaveData, GOT 0xac5e48) byte +0x20, read by
// CVPDataBase::IsCheatEnable (ELF 0x321e84) and toggled on the Extras screen through SetCheatEnable (0x321ed8):
//   0x01 Triple EXP  0x02 Materialism  0x04 Double Damage  0x08 Immunity  0x10 Quick Healer
//
// The file's values are applied after every CVPSystemData::Load (valkyrie_settings_after_system_load, called by
// lift/collection_unlock_port.cpp) and once the database exists; a value changed in game is written back to the file
// (valkyrie_settings_frame, called every frame by src/game_main.cpp).
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>

#include "native_port/audio/custom_sfx.h"
#include "native_port/audio/sound_mixer.h"
#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/src/vp_settings.h"

namespace {

unsigned char *database() { return *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xb23d48)); }

unsigned char *system_save() {
    auto *slot = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac5e48));
    return slot != nullptr ? *reinterpret_cast<unsigned char **>(slot) : nullptr;
}

const char *const kTextSpeeds[] = {"instant", "fast", "normal", "slow", nullptr};
const char *const kGamepadModes[] = {"simple", "classic", nullptr};

struct Option {
    const char *path;
    unsigned offset;
    int min, max;
    const char *const *names;  // enum names (value = index), or nullptr
    bool boolean;
};

const Option kOptions[] = {
    {"options.text_speed", 0x1c, 0, 3, kTextSpeeds, false},
    {"options.bgm_volume", 0x04, 0, 100, nullptr, false},
    {"options.se_volume", 0x08, 0, 100, nullptr, false},
    {"options.voice_volume", 0x0c, 0, 100, nullptr, false},
    {"options.auto_battle", 0x18, 0, 1, nullptr, true},
    {"options.face_display", 0x14, 0, 1, nullptr, true},
    {"options.gamepad", 0x10, 0, 1, kGamepadModes, false},
};

struct Extra {
    const char *path;
    unsigned char bit;
};

const Extra kExtras[] = {
    {"extras.triple_exp", 0x01},   {"extras.materialism", 0x02}, {"extras.double_damage", 0x04},
    {"extras.immunity", 0x08},     {"extras.quick_healer", 0x10},
};

int read_int(const unsigned char *p, unsigned off) {
    int v;
    std::memcpy(&v, p + off, 4);
    return v;
}

void write_int(unsigned char *p, unsigned off, int v) { std::memcpy(p + off, &v, 4); }

// The file's value for an option, or false.
bool option_from_file(const Option &o, int *out) {
    if (o.boolean) {
        bool b;
        if (!vp_settings_bool(o.path, &b)) return false;
        *out = b ? 1 : 0;
        return true;
    }
    if (o.names != nullptr) {
        std::string s;
        if (vp_settings_string(o.path, &s)) {
            for (int k = 0; o.names[k] != nullptr; ++k) {
                if (s == o.names[k]) {
                    *out = k;
                    return true;
                }
            }
            std::fprintf(stderr, "settings: %s: '%s' is not one of the choices; ignored\n", o.path, s.c_str());
            return false;
        }
    }
    int v;
    if (!vp_settings_int(o.path, &v)) return false;
    if (v < o.min) v = o.min;
    if (v > o.max) v = o.max;
    *out = v;
    return true;
}

void option_to_file(const Option &o, int v) {
    if (o.boolean) {
        vp_settings_set_bool(o.path, v != 0);
    } else if (o.names != nullptr && v >= o.min && v <= o.max) {
        vp_settings_set_string(o.path, o.names[v]);
    } else {
        vp_settings_set_int(o.path, v);
    }
}

// What the game held after the last apply or write-back: a difference is a change made in game.
struct Snapshot {
    bool valid = false;
    int options[sizeof kOptions / sizeof kOptions[0]] = {};
    bool extras_valid = false;  // the system save existed at the snapshot
    unsigned char extras = 0;
};
Snapshot g_snap;

void take_snapshot(const unsigned char *db, const unsigned char *save) {
    for (std::size_t k = 0; k < sizeof kOptions / sizeof kOptions[0]; ++k) g_snap.options[k] = read_int(db, kOptions[k].offset);
    g_snap.extras = save != nullptr ? save[0x20] & 0x1f : 0;
    g_snap.extras_valid = save != nullptr;
    g_snap.valid = true;
}

void apply(unsigned char *db, unsigned char *save) {
    for (const Option &o : kOptions) {
        int v;
        if (option_from_file(o, &v)) write_int(db, o.offset, v);
    }
    if (save != nullptr) {
        for (const Extra &e : kExtras) {
            bool on;
            if (!vp_settings_bool(e.path, &on)) continue;
            save[0x20] = static_cast<unsigned char>(on ? save[0x20] | e.bit : save[0x20] & ~e.bit);
        }
    }
    take_snapshot(db, save);
}

}  // namespace

void valkyrie_settings_after_system_load() {
    if (!vp_settings_present()) return;
    unsigned char *db = database();
    if (db == nullptr) return;
    apply(db, system_save());
}

namespace {
// Debug: VALKYRIE_SCAN=<frame>:<v1>,<v2>,... lists where .data / .bss hold those values as u16 or u32 at that frame
// (to find game state such as the party's stats).
void debug_scan() {
    static const char *spec = std::getenv("VALKYRIE_SCAN");
    static int frame = 0;
    ++frame;
    if (spec == nullptr) return;
    int at = 0;
    if (std::sscanf(spec, "%d:", &at) != 1 || at != frame) return;
    const char *p = std::strchr(spec, ':');
    while (p != nullptr && *p != '\0') {
        ++p;
        const unsigned v = static_cast<unsigned>(std::strtoul(p, nullptr, 10));
        int hits = 0;
        for (unsigned long a = 0xac6000UL; a + 4 <= 0xc90c18UL && hits < 64; a += 2) {
            std::uint16_t h;
            std::uint32_t w;
            std::memcpy(&h, &LIFT_DATA_AT(a), 2);
            std::memcpy(&w, &LIFT_DATA_AT(a), 4);
            if (h == v || (a % 4 == 0 && w == v)) {
                std::fprintf(stderr, "scan %u: 0x%lx %s\n", v, a, w == v ? "u32" : "u16");
                ++hits;
            }
        }
        p = std::strchr(p, ',');
    }
    // The buffers CVPDataBase (and CCommonMemory, GOT 0xac1c60) point to (+0x10..+0x80), 0x8000 bytes each.
    for (int which = 0; which < 2; ++which) {
    unsigned char *db = database();
    if (which == 1) {
        auto *slot = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac1c60));
        db = slot != nullptr ? *reinterpret_cast<unsigned char **>(slot) : nullptr;
        std::fprintf(stderr, "scan common memory %p\n", static_cast<void *>(db));
        unsigned char *com = db != nullptr ? *reinterpret_cast<unsigned char **>(db + 24) : nullptr;
        unsigned char *sv = *reinterpret_cast<unsigned char **>(database() + 0x28);
        if (com != nullptr && sv != nullptr) {
            std::fprintf(stderr, "scan mirror +8 %u +12 %u | common +0x168 %u +0x16c %u +0x164 %u +0x170 %u\n",
                         *reinterpret_cast<std::uint32_t *>(sv + 8), *reinterpret_cast<std::uint32_t *>(sv + 12),
                         *reinterpret_cast<std::uint32_t *>(com + 0x168), *reinterpret_cast<std::uint32_t *>(com + 0x16c),
                         *reinterpret_cast<std::uint32_t *>(com + 0x164), *reinterpret_cast<std::uint32_t *>(com + 0x170));
        }
    }
    if (db == nullptr) continue;
    for (unsigned off : which == 0 ? std::initializer_list<unsigned>{0x28, 0x30} : std::initializer_list<unsigned>{24, 56, 104}) {
        unsigned char *buf;
        std::memcpy(&buf, db + off, 8);
        std::fprintf(stderr, "scan db+0x%x = %p\n", off, static_cast<void *>(buf));
        if (buf == nullptr || reinterpret_cast<std::uintptr_t>(buf) < 0x100000000ULL) continue;
        const char *q = std::strchr(spec, ':');
        while (q != nullptr && *q != '\0') {
            ++q;
            const unsigned v = static_cast<unsigned>(std::strtoul(q, nullptr, 10));
            int hits = 0;
            for (unsigned k = 0; k + 4 <= 0x8000 && hits < 16; k += 2) {
                std::uint16_t h;
                std::memcpy(&h, buf + k, 2);
                if (h == v) {
                    std::fprintf(stderr, "scan %u: db+0x%x -> +0x%x\n", v, off, k);
                    ++hits;
                }
            }
            q = std::strchr(q, ',');
        }
    }
    }
}

// Debug: VALKYRIE_DUMP_BATTLE=<frame>[,<frame>...]: the PS1 battle's two CHAR_ACTION groups (battle work at GOT
// 0xac3850: party pointers +1728, count +2296; enemies +1760, count +2300) with each one's u32s around HP (+2016).
void debug_battle() {
    static const char *spec = std::getenv("VALKYRIE_DUMP_BATTLE");
    static int frame = 0;
    ++frame;
    if (spec == nullptr) return;
    bool now = false;
    for (const char *p = spec; p != nullptr && *p != '\0'; p = std::strchr(p, ',') ? std::strchr(p, ',') + 1 : nullptr) {
        if (std::atoi(p) == frame) now = true;
    }
    if (!now) return;
    auto *slot = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac3850));
    unsigned char *b = slot != nullptr ? *reinterpret_cast<unsigned char **>(slot) : nullptr;
    std::fprintf(stderr, "battle @%d: work %p phase %d flag2560 %d\n", frame, static_cast<void *>(b),
                 b != nullptr ? *reinterpret_cast<int *>(b + 2500) : -1, b != nullptr ? b[2560] : -1);
    // VALKYRIE_TEST_PARTY_HP=<hp> (with VALKYRIE_DUMP_BATTLE): the party's DME set to <hp> at the first dump.
    static bool hp_set = false;
    if (const char *t = std::getenv("VALKYRIE_TEST_PARTY_HP"); t != nullptr && b != nullptr && !hp_set) {
        hp_set = true;
        int count;
        std::memcpy(&count, b + 2296, 4);
        for (int i = 0; i < count && i < 8; ++i) {
            unsigned char *a;
            std::memcpy(&a, b + 1728 + i * 8, 8);
            const std::uint32_t hp = static_cast<std::uint32_t>(std::atoi(t));
            if (a != nullptr) std::memcpy(a + 2016, &hp, 4);
        }
        std::fprintf(stderr, "battle: party DME set to %s\n", t);
    }
    if (b == nullptr) return;
    for (int g = 0; g < 2; ++g) {
        int count;
        std::memcpy(&count, b + (g == 0 ? 2296 : 2300), 4);
        std::fprintf(stderr, "battle group %d: %d\n", g, count);
        for (int i = 0; i < count && i < 8; ++i) {
            unsigned char *a;
            std::memcpy(&a, b + (g == 0 ? 1728 : 1760) + i * 8, 8);
            if (a == nullptr) continue;
            std::fprintf(stderr, "  [%d] %p side %d:", i, static_cast<void *>(a), a[420]);
            for (int off = 1984; off < 2064; off += 4) {
                std::int32_t v;
                std::memcpy(&v, a + off, 4);
                std::fprintf(stderr, " %d:%d", off, v);
            }
            std::fprintf(stderr, "\n");
        }
    }
}

}  // namespace

void valkyrie_cheats_frame();
void valkyrie_unlock_cheats_frame();  // lift/cheat_unlock_port.cpp
void valkyrie_camp_settings_frame();  // lift/camp_settings_menu_port.cpp
void valkyrie_save_pages_install();   // lift/save_pages_port.cpp
void valkyrie_battle_win_auto_install();  // lift/battle_win_auto_port.cpp
void valkyrie_party_bars_install();       // lift/battle_party_bars_port.cpp

void valkyrie_settings_frame() {
    debug_scan();
    debug_battle();
    valkyrie_unlock_cheats_frame();
    valkyrie_camp_settings_frame();
    valkyrie_save_pages_install();
    valkyrie_battle_win_auto_install();
    valkyrie_party_bars_install();
    valkyrie_cheats_frame();  // also without a settings file: the camp settings page can turn cheats on for the run
    if (!vp_settings_present()) return;
    unsigned char *db = database();
    if (db == nullptr) return;
    unsigned char *save = system_save();
    if (!g_snap.valid || (save != nullptr && !g_snap.extras_valid)) {
        apply(db, save);
        return;
    }
    for (std::size_t k = 0; k < sizeof kOptions / sizeof kOptions[0]; ++k) {
        const int v = read_int(db, kOptions[k].offset);
        if (v != g_snap.options[k]) {
            g_snap.options[k] = v;
            option_to_file(kOptions[k], v);
        }
    }
    if (save != nullptr) {
        const unsigned char extras = save[0x20] & 0x1f;
        if (extras != g_snap.extras) {
            for (const Extra &e : kExtras) {
                if ((extras ^ g_snap.extras) & e.bit) vp_settings_set_bool(e.path, (extras & e.bit) != 0);
            }
            g_snap.extras = extras;
        }
    }
}

// ---- Gameplay cheats (vp-settings.ini "cheats") ------------------------------------------------------------------
//
// The PS1 battle's work area (GOT 0xac3850 -> pointer) holds the fighters as CHAR_ACTION pointers: the party at +1728
// (count +2296), the enemies at +1760 (count +2300); a fighter's DME (HP) is the u32 at +2016, its maximum at +2020,
// and Check_EnemyAllDead (ELF 0x52f298) counts a side as beaten when every DME is 0. Set_DeadPram (ELF 0x4e3d5c)
// puts a fighter in its dying state (lift/cheat_dead_port.cpp wraps it for cheats.infinite_hp).
// Outside battle (CVPDataBase +0x28 = SAVEDATA, +0x30 = PARTYDATA[] of 0xec bytes per character, CampDataBaseManager):
// SAVEDATA +0x8 Materialize Points (getMatPower / addMatPower, ELF 0x362638 / 0x362690, capped at 999,999,999),
// +0xc the Exp. Orb (getExpJewel, 0x3632cc); PARTYDATA +0xac DME, +0xb0 its maximum.
bool valkyrie_battle_active();  // src/game_main.cpp
bool valkyrie_title_active();   // src/game_main.cpp: the title screen or its menus

namespace {

bool cheat(const char *name) {
    bool on = false;
    vp_settings_bool(name, &on);
    return on;
}

struct Cheats {
    bool unlimited = cheat("cheats.unlimited_hp_mp_exp");
    bool never_die = cheat("cheats.infinite_hp");
};

// Read every time (cheap): the camp settings page (camp_settings_menu_port.cpp) changes them while the game runs.
Cheats cheats() { return Cheats{}; }

unsigned char *battle_work() {
    auto *slot = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac3850));
    return slot != nullptr ? *reinterpret_cast<unsigned char **>(slot) : nullptr;
}

// Calls fn(CHAR_ACTION*) for each fighter of a side (0 party, 1 enemies) of the battle in progress.
// Only while the battle is fought (phase +2500: 2-5 fighting, 6-7 the victory starting): before and after, the
// fighter pointers may name memory not set up yet or already freed.
template <class Fn>
void each_fighter(int side, Fn fn) {
    unsigned char *b = valkyrie_battle_active() ? battle_work() : nullptr;
    if (b == nullptr) return;
    std::int32_t phase;
    std::memcpy(&phase, b + 2500, 4);
    if (phase < 2 || phase > 7) return;
    int count;
    std::memcpy(&count, b + (side == 0 ? 2296 : 2300), 4);
    for (int i = 0; i < count && i < 16; ++i) {
        unsigned char *a;
        std::memcpy(&a, b + (side == 0 ? 1728 : 1760) + i * 8, 8);
        if (a != nullptr) fn(a);
    }
}

void refill_fighter(unsigned char *a) {
    std::uint32_t hp, max;
    std::memcpy(&hp, a + 2016, 4);
    std::memcpy(&max, a + 2020, 4);
    if (hp > 0 && hp < max) std::memcpy(a + 2016, &max, 4);
}

constexpr std::uint32_t kResourceMax = 999999;

unsigned char *common_memory() {
    auto *slot = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac1c60));
    return slot != nullptr ? *reinterpret_cast<unsigned char **>(slot) : nullptr;
}

// PARTYDATA[25] (0xec bytes each; cheat_unlock_port.cpp). Going past it (this once looped over 64) wrote DME into
// whatever followed the array on the heap, every frame: the crashes at battle start and in SpriteStudio players.
constexpr int kPartyCount = 25;

void refill_party(unsigned char *party) {
    if (party == nullptr) return;
    for (int i = 0; i < kPartyCount; ++i) {  // every character's DME at its maximum
        unsigned char *c = party + i * 0xec;
        std::uint16_t hp, max;
        std::memcpy(&hp, c + 0xac, 2);
        std::memcpy(&max, c + 0xb0, 2);
        if (max != 0 && hp != 0 && hp < max) std::memcpy(c + 0xac, &max, 2);
    }
}

void top_up(unsigned char *p) {
    std::uint32_t v;
    std::memcpy(&v, p, 4);
    if (v < kResourceMax) std::memcpy(p, &kResourceMax, 4);
}

// The game keeps two copies: the Android side's (CVPDataBase) and the PS1 game's work area (CCommonMemory, GOT
// 0xac1c60: +24 the work memory, Materialize Points at +0x168; +104 its PARTYDATA array), which the camp shows.
void apply_unlimited() {
    if (unsigned char *db = database()) {
        unsigned char *save, *party;
        std::memcpy(&save, db + 0x28, 8);
        std::memcpy(&party, db + 0x30, 8);
        if (save != nullptr) {
            top_up(save + 0x8);  // Materialize Points
            top_up(save + 0xc);  // Exp. Orb (the Android version's own)
        }
        refill_party(party);
    }
    if (unsigned char *cm = common_memory()) {
        unsigned char *work, *party;
        std::memcpy(&work, cm + 24, 8);
        std::memcpy(&party, cm + 104, 8);
        if (work != nullptr) top_up(work + 0x168);
        refill_party(party);
    }
}

}  // namespace

// cheats.infinite_hp: a party member about to die keeps full DME instead (lift/cheat_dead_port.cpp).
bool valkyrie_cheat_spare_fighter(unsigned char *a) {
    if (!cheats().never_die || a == nullptr || a[420] != 0) return false;  // +420: 1 for enemies
    std::uint32_t max;
    std::memcpy(&max, a + 2020, 4);
    if (max == 0) return false;
    std::memcpy(a + 2016, &max, 4);
    return true;
}

namespace {
int g_win_countdown = 0;

// Starts the victory as BattlePhageManage (ELF 0x539c14, at 0x53a3c4) does once the last enemy falls: a battle task
// (one of 127 slots of 176 bytes from battle +1480 +0xc4, in use where battle +0x1b49 + slot is set) that runs
// ELF 0x547214 after 60 frames, and phase 6. 0x547214 fades the battle music out, loads and starts the victory song
// (Sound Mode 33) and then goes on to the victory (0x543bf0: phase 7). Not for battle 0x5d (+2304), which the game
// ends its own way; false then, or when no slot is free.
bool start_victory(unsigned char *b) {
    std::int32_t battle_id;
    std::memcpy(&battle_id, b + 2304, 4);
    if (battle_id == 0x5d) return false;
    unsigned char *tasks;
    std::memcpy(&tasks, b + 1480, 8);
    if (tasks == nullptr) return false;
    for (int i = 0; i < 0x7f; ++i) {
        if (b[0x1b49 + i] != 0) continue;
        unsigned char *e = tasks + 0xc4 + 176 * i;
        std::memset(e - 20, 0, 176);
        b[0x1b49 + i] = 0xff;
        e[-12] = static_cast<unsigned char>(i + 1);
        const std::uint16_t zero16 = 0;
        std::memcpy(e - 11, &zero16, 2);
        const std::int32_t delay = 60;
        std::memcpy(e, &delay, 4);
        const std::uint64_t fn = 0x547214;
        std::memcpy(e - 20, &fn, 8);
        const std::int32_t phase = 6;
        std::memcpy(b + 2500, &phase, 4);
        return true;
    }
    return false;
}  // frames until the felled battle is declared won (the enemies' fall plays first)
}  // namespace

// Every enemy still standing falls (DME 0, then Set_DeadPram as when a blow finishes it); the victory follows.
bool g_fell_pending = false;
// VALKYRIE_TEST_WIN_NET (headless tests of the safety net): 1 = the press fells no one (the battle stays undecided),
// 2 = that and the net does not start the victory task either (the victory song is started directly).
int win_net_test() {
    static const int v = std::getenv("VALKYRIE_TEST_WIN_NET") ? std::atoi(std::getenv("VALKYRIE_TEST_WIN_NET")) : 0;
    return v;
}
void fell_enemies() {
    g_fell_pending = false;
    if (win_net_test() > 0) {
        std::fprintf(stderr, "cheat: win battle: test, no enemy felled\n");
        return;
    }
    int felled = 0;
    each_fighter(1, [&](unsigned char *a) {
        std::uint32_t hp;
        std::memcpy(&hp, a + 2016, 4);
        if (hp == 0) return;
        const std::uint32_t zero = 0;
        std::memcpy(a + 2016, &zero, 4);
        reinterpret_cast<void (*)(void *)>(lift_resolve(0x4e3d5cUL))(a);  // Set_DeadPram
        ++felled;
    });
    std::fprintf(stderr, "cheat: win battle (%d enemies felled)\n", felled);
    if (felled > 0 || g_win_countdown == 0) g_win_countdown = 60;
}

// True once the Auto-Victory button was pressed in the running battle (lift/battle_win_auto_port.cpp keeps the battle
// menu shut from then on).
extern bool g_battle_won;
bool valkyrie_battle_auto_won() { return g_battle_won && valkyrie_battle_active(); }

// The win button's gate: the frame the running battle started (-1: none), and whether the button already won it.
long valkyrie_movie_frames();  // lift/xp_movie_port.cpp: 60 Hz ticks presented
long g_battle_since = -1;
bool g_battle_won = false;
long g_won_at = 0;          // the frame the button was pressed
bool g_win_forced = false;  // the 6 s safety net has fired in this battle
bool g_win_final = false;   // phase 7 was set directly (with the victory song started by hand)
bool valkyrie_play_bgm_track(int track);  // lift/lib_cri_sound_manager_port.cpp
bool valkyrie_battle_menu_or_tutorial_open();  // src/game_main.cpp
void win_gate_tick() {
    if (!valkyrie_battle_active()) {
        g_battle_since = -1;
        g_battle_won = false;
        g_win_forced = false;
        g_win_final = false;
        g_win_countdown = 0;
        g_fell_pending = false;
    } else if (g_battle_since < 0) {
        g_battle_since = valkyrie_movie_frames();
    }
}

// Every frame (valkyrie_settings_frame).
void valkyrie_cheats_frame() {
    win_gate_tick();
    unsigned char *bw = valkyrie_battle_active() ? battle_work() : nullptr;
    int bphase = -1;
    if (bw != nullptr) std::memcpy(&bphase, bw + 2500, 4);
    // The victory is never forced while the battle menu or a tutorial page is open (it then never went on): the
    // countdown waits for it to close.
    const bool held = bw != nullptr && valkyrie_battle_menu_or_tutorial_open();
    if (g_win_countdown == 1 && held) g_win_countdown = 2;
    if (g_fell_pending && bw != nullptr && !held) {
        fell_enemies();
        g_won_at = valkyrie_movie_frames();  // the 6 s safety net counts from here
    }
    // Safety net: 6 s after the press the battle has not reached its victory (phase 7 on). Before the victory task
    // (phase 2-5) it is started now, music and all; if that cannot be done, or the task itself is stuck (phase 6), or
    // 4 s more pass without phase 7, the victory song (Sound Mode track 33) is started directly and phase 7 set.
    const long since_press = valkyrie_movie_frames() - g_won_at;
    if (g_battle_won && bw != nullptr && !held && !g_win_forced && bphase >= 2 && bphase <= 6 && since_press >= 6 * 60) {
        g_win_forced = true;
        g_win_countdown = 0;
        if (bphase <= 5 && win_net_test() < 2 && start_victory(bw)) {
            std::fprintf(stderr, "cheat: win battle: still phase %d 6 s after the press -> victory task\n", bphase);
        } else {
            valkyrie_play_bgm_track(33);
            const int win = 7;
            std::memcpy(bw + 2500, &win, 4);
            g_win_final = true;
            std::fprintf(stderr, "cheat: win battle: still phase %d 6 s after the press -> victory\n", bphase);
        }
    }
    if (g_win_forced && !g_win_final && bw != nullptr && !held && bphase >= 2 && bphase <= 6 && since_press >= 10 * 60) {
        g_win_final = true;
        valkyrie_play_bgm_track(33);
        const int win = 7;
        std::memcpy(bw + 2500, &win, 4);
        std::fprintf(stderr, "cheat: win battle: still phase %d 10 s after the press -> victory\n", bphase);
    }
    if (g_win_countdown > 0 && --g_win_countdown == 0) {
        unsigned char *b = bw;
        int phase = bphase;
        if (b != nullptr && phase >= 2 && phase <= 5) {
            if (start_victory(b)) {
                std::fprintf(stderr, "cheat: win battle: phase %d -> victory task\n", phase);
            } else {
                // Phase 7 starts the victory directly (the battle loop at ELF 0x4faadc then plays it and moves on to
                // 8), without its music.
                const int win = 7;
                std::memcpy(b + 2500, &win, 4);
                std::fprintf(stderr, "cheat: win battle: phase %d -> victory\n", phase);
            }
        }
    }
    if (cheats().unlimited || cheats().never_die) each_fighter(0, refill_fighter);
    // Not on the title screen: no game is loaded there, and the data pointers may name memory the title's menus now
    // use (switching the cheat on in Title > Options > Cheats & Unlocks then corrupted the heap).
    if (cheats().unlimited && !valkyrie_title_active()) apply_unlimited();
}

// cheats.win_battle ("Auto-Victory Button" in the settings pages), read live. Left out, it is on when a key or button
// is set in cheats.win_battle_key / win_battle_button (those settings once were the only switch).
bool valkyrie_cheat_win_enabled() {
    bool on = false;
    if (vp_settings_bool("cheats.win_battle", &on)) return on;
    for (const char *k : {"cheats.win_battle_key", "cheats.win_battle_button"}) {
        std::string v;
        if (vp_settings_string(k, &v) && !v.empty()) return true;
    }
    return false;
}

// The Auto-Victory button's sound: se-179 from the custom-sfx folder (audio/custom_sfx.h), on the host's cue voice at
// the Settings screen's SE volume (CVPDataBase +0x08, 0-100). Nothing plays without the file.
void play_win_cue() {
    auto pcm = valkyrie::audio::custom_sfx_open(179);
    if (!pcm) return;
    float se = 0.5f;
    if (const unsigned char *db = database()) se = static_cast<float>(std::clamp(read_int(db, 0x08), 0, 100)) / 100.0f;
    valkyrie::audio::play_file(valkyrie::audio::kCueVoice, std::move(pcm), std::sqrt(se), 0.0f);
}

// The win button: F9 / R3 in a battle, or cheats.win_battle_key / win_battle_button (the host sends
// kHostWinBattleKey), while the switch is on. Every enemy still standing falls (DME 0, then Set_DeadPram as when a
// blow finishes it), and the battle ends as a victory. False when it did nothing (switch off, or no battle).

// The win button: from 4 seconds into a battle (the battle field is still being assembled before that, and a press
// does nothing), and once per battle (a press after it was won does nothing either, so its sound plays once).
bool valkyrie_cheat_win_battle() {
    if (!valkyrie_cheat_win_enabled() || !valkyrie_battle_active()) return false;
    const bool early = g_battle_since < 0 || valkyrie_movie_frames() - g_battle_since < 4 * 60;
    if (g_battle_won || early) {
        std::fprintf(stderr, "cheat: win battle: %s\n", g_battle_won ? "already won" : "battle just started");
        return true;  // the key is still the win button: not passed on
    }
    g_battle_won = true;
    g_won_at = valkyrie_movie_frames();
    play_win_cue();
    // With the battle menu or a tutorial page open, the enemies fall once it has closed: felled under the menu, the
    // menu never finished closing and the battle stopped.
    if (valkyrie_battle_menu_or_tutorial_open()) {
        g_fell_pending = true;
        std::fprintf(stderr, "cheat: win battle: waiting for the battle menu to close\n");
    } else {
        fell_enemies();
    }
    return true;
}
