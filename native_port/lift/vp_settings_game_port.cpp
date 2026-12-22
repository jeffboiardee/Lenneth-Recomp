// vp-settings.json in the game (src/vp_settings.h): the Settings screen's options and the Extras toggles.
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
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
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

void valkyrie_settings_frame() {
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

// cheats.win_battle_key / cheats.win_battle_button (the host sends kHostWinBattleKey).
void valkyrie_cheat_win_battle() { std::fprintf(stderr, "cheat: win battle (not available yet)\n"); }
