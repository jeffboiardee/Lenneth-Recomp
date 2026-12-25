// Controller rumble, from the PS1 game's own vibration code. The Android release kept most of that code but never passed
// its result on:
//   battle: Set_VibratePad(pad, ticks, motor, strength) (ELF 0x514ebc; 118 calls: attacks, special attacks, Set_Quake)
//     writes the strength into the battle work area (GOT 0xac3850 -> pointer) at +0x2514 + pad * 2 + motor and starts a
//     task, VibratePad_Control (ELF 0x514e68), which clears the byte when the ticks run out. Nothing reads it.
//   field: Field::SetupActuater(pad, small, large, ticks) (ELF 0x4930f4; traps, explosions, scripted scenes) starts
//     Field::ActuaterProcess (ELF 0x493150), which only counts the ticks down: the two motor values are dropped.
// The motors are the DualShock's: 0 the small one (on / off: every caller gives 1), 1 the large one (0-255).
//
// Some attacks drove the motors directly on the PS1, and the Android release has no trace of that: breath attacks, the
// roars of the wolf, demon and Dark Lord monsters, and the special attacks of Rauly, Lucian, Jayle, Jun and Freya. Their
// strengths and times (kPs1 below) are those of the US PS1 release.
//
// vp-settings.ini: input.rumble_intensity (0-100, 0 = off, default 100); the Settings screen's Rumble Intensity row
// (lift/settings_menu_port.cpp), or the launcher. VALKYRIE_TRACE_RUMBLE=1 logs every change of the motors (also without a
// controller).
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/src/host_window.h"
#include "native_port/src/vp_settings.h"

extern "C" uint64_t lift_x8_pass;

bool valkyrie_battle_fighting();  // src/game_main.cpp: a battle, with no menu, tutorial page or victory screen open
bool valkyrie_movie_playing();    // lift/xp_movie_port.cpp

struct lift_x01 {
    uint64_t a, b;
};

namespace {

using Clock = std::chrono::steady_clock;
using std::chrono::milliseconds;

constexpr const char *kKey = "input.rumble_intensity";
constexpr unsigned kMotors = 0x2514;
constexpr unsigned kPhase = 2500;  // 2-5 fighting, 6-7 the victory starting (see vp_settings_game_port.cpp)
// The small motor's level when on: below the large one's full level, as the DualShock's is the weaker of the two.
constexpr float kSmallLevel = 0.75f;
// The longest vibration asked for is 230 ticks. Motors unchanged for this long mean the task that clears them is gone.
constexpr auto kStuck = std::chrono::seconds(10);
// Motors set by a function that runs every frame are dropped when it has not run for this long (a menu opened, or the
// attack was cut short).
constexpr auto kStale = milliseconds(250);

struct Motors {
    int small = 0, large = 0;
};

Clock::time_point g_preview_until{};
Motors g_field, g_attack;             // the field's, and the attacks' that only the PS1 drove
Clock::time_point g_field_seen{}, g_attack_seen{};

// The PS1's values for the attacks below. A Shot is the large motor at that strength for that many ticks.
struct Shot {
    int ticks, strength;
};
struct {
    int breath_max = 255;                      // breath attacks: the large motor's limit
    int roar = 1;                              // wolf, demon, Dark Lord: the small motor
    int rauly_base = 48;                       // the large motor's level at the start of Rauly's effect
    int freya_charge = 56, freya_strike = 96;  // the large motor
    Shot lucian{40, 240}, lucian_hit{10, 240}, jail{40, 240}, jail_hit{10, 240}, jun{40, 240}, jun_hit{10, 200};
} const kPs1;

void set_attack(int small, int large) {
    g_attack = {small, std::clamp(large, 0, 255)};
    g_attack_seen = Clock::now();
}
void keep_attack() { g_attack_seen = Clock::now(); }

template <typename T>
T rd(uint64_t p, unsigned long off) {
    T v;
    std::memcpy(&v, reinterpret_cast<const unsigned char *>(p) + off, sizeof v);
    return v;
}

// ---- hooks ---------------------------------------------------------------------------------------------------------

#define RUMBLE_PARAMS                                                                                               \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, double d0, \
        double d1, double d2, double d3, double d4, double d5, double d6, double d7
#define RUMBLE_ARGS a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7

using Fn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double,
                        double, double, double, double, double, double);

// A function of the table wrapped by hook_<name>; the original is called with lift_x8_pass / lift_sp_pass as they came.
#define RUMBLE_HOOK(name)          \
    void *g_orig_##name = nullptr; \
    lift_x01 hook_##name(RUMBLE_PARAMS)
#define RUMBLE_ORIG(name) reinterpret_cast<Fn>(g_orig_##name)(RUMBLE_ARGS)

void install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end()) {
        std::fprintf(stderr, "rumble: nothing registered at 0x%lx\n", vaddr);
        return;
    }
    *orig = it->second;
    it->second = hook;
}
#define RUMBLE_INSTALL(vaddr, name) install(vaddr, &g_orig_##name, reinterpret_cast<void *>(&hook_##name))

// Field::SetupActuater(unsigned char pad, char small, char large, int ticks)
RUMBLE_HOOK(field_setup) {
    const lift_x01 r = RUMBLE_ORIG(field_setup);
    g_field = {static_cast<int>(a1 & 0xff), static_cast<int>(a2 & 0xff)};
    if (static_cast<std::int32_t>(a3) <= 0) g_field = {};
    g_field_seen = Clock::now();
    return r;
}
// Field::ActuaterProcess(ACTIONDATA *): +0x10 the ticks left
RUMBLE_HOOK(field_process) {
    const lift_x01 r = RUMBLE_ORIG(field_process);
    if (rd<std::int32_t>(a0, 0x10) <= 0) g_field = {};
    g_field_seen = Clock::now();
    return r;
}

// The attack function running, for the calls it makes to functions that everything uses.
enum class In {
    kNone, kJail, kJailHit, kJun, kJunHit, kLucian, kLucianHit, kFreya, kWolf, kDemon, kDarkLord
};
In g_in = In::kNone;
struct Inside {
    const In before;
    explicit Inside(In in) : before(g_in) { g_in = in; }
    ~Inside() { g_in = before; }
};

// The battle's own vibration, as the PS1 calls it here.
void vibrate(const Shot &s) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    lift_fcall(0x514ebcUL, 0, s.ticks, 1, s.strength);
}

// Special attacks: a vibration when a hit lands (Attack_Success), or with the flash (Lucian).
RUMBLE_HOOK(jail) { Inside in(In::kJail); return RUMBLE_ORIG(jail); }
RUMBLE_HOOK(jail_hit) { Inside in(In::kJailHit); return RUMBLE_ORIG(jail_hit); }
RUMBLE_HOOK(jun) { Inside in(In::kJun); return RUMBLE_ORIG(jun); }
RUMBLE_HOOK(jun_hit) { Inside in(In::kJunHit); return RUMBLE_ORIG(jun_hit); }
RUMBLE_HOOK(lucian) { Inside in(In::kLucian); return RUMBLE_ORIG(lucian); }
RUMBLE_HOOK(lucian_hit) { Inside in(In::kLucianHit); return RUMBLE_ORIG(lucian_hit); }

RUMBLE_HOOK(attack_success) {
    const In in = g_in;
    const lift_x01 r = RUMBLE_ORIG(attack_success);
    if (in == In::kJail) vibrate(kPs1.jail);
    if (in == In::kJailHit) vibrate(kPs1.jail_hit);
    if (in == In::kJun) vibrate(kPs1.jun);
    if (in == In::kJunHit) vibrate(kPs1.jun_hit);
    return r;
}
RUMBLE_HOOK(flash) {
    const In in = g_in;
    const lift_x01 r = RUMBLE_ORIG(flash);
    // Lucian's attack flashes twice; the second one (this FlashParam) comes with the vibration.
    if (in == In::kLucian && a0 == reinterpret_cast<uint64_t>(&LIFT_DATA_AT(0x915e38UL))) vibrate(kPs1.lucian);
    if (in == In::kLucianHit) vibrate(kPs1.lucian_hit);
    return r;
}

// Roars: the small motor runs from the roar's motion (Set_NewMotion, with its sounds, Set_PlayMultiSe, right after it)
// until the attack's step (CHAR_ACTION +0x8a0) moves on.
bool g_roar_motion = false, g_roar_started = false;
uint64_t g_roar_self = 0;
std::uint8_t g_roar_step = 0;

RUMBLE_HOOK(new_motion) {
    const int id = static_cast<std::int32_t>(a1);
    g_roar_motion = (g_in == In::kWolf && id == 7) || (g_in == In::kDemon && id == 0x29) || (g_in == In::kDarkLord && id == 0x34);
    const In in = g_in;
    const lift_x01 r = RUMBLE_ORIG(new_motion);
    if (in == In::kFreya && id == 0x36) set_attack(0, kPs1.freya_strike);
    return r;
}
RUMBLE_HOOK(multi_se) {
    if (g_roar_motion) g_roar_started = true;
    g_roar_motion = false;
    return RUMBLE_ORIG(multi_se);
}

lift_x01 roar(In kind, void *orig, int small, RUMBLE_PARAMS) {
    lift_x01 r;
    g_roar_motion = g_roar_started = false;
    {
        Inside in(kind);
        r = reinterpret_cast<Fn>(orig)(RUMBLE_ARGS);
    }
    const auto step = rd<std::uint8_t>(a0, 0x8a0);
    if (g_roar_started) {
        g_roar_self = a0;
        g_roar_step = step;
        set_attack(small, 0);
    } else if (g_roar_self == a0) {
        if (step == g_roar_step) {
            keep_attack();
        } else {
            g_roar_self = 0;
            set_attack(0, 0);
        }
    }
    g_roar_motion = g_roar_started = false;
    return r;
}
RUMBLE_HOOK(wolf) { return roar(In::kWolf, g_orig_wolf, kPs1.roar, RUMBLE_ARGS); }
RUMBLE_HOOK(demon) { return roar(In::kDemon, g_orig_demon, kPs1.roar, RUMBLE_ARGS); }
RUMBLE_HOOK(demon2) { return roar(In::kDemon, g_orig_demon2, kPs1.roar, RUMBLE_ARGS); }
RUMBLE_HOOK(dark_lord) { return roar(In::kDarkLord, g_orig_dark_lord, kPs1.roar, RUMBLE_ARGS); }

// Breath attacks: the large motor follows the breath's strength (+0x3c, up to about 0x800).
void breath(uint64_t self) { set_attack(0, std::min(rd<std::int32_t>(self, 0x3c) / 16, kPs1.breath_max)); }
#define RUMBLE_BREATH(name)                        \
    RUMBLE_HOOK(name) {                            \
        const lift_x01 r = RUMBLE_ORIG(name);      \
        breath(a0);                                \
        return r;                                  \
    }
RUMBLE_BREATH(breath_blood_bane)
RUMBLE_BREATH(breath_banshee)
RUMBLE_BREATH(breath_dragon_zombie)
RUMBLE_BREATH(breath_chimera)
RUMBLE_BREATH(breath_mando)
RUMBLE_BREATH(breath_succubus)

// Rauly's effect: while it builds up and holds (step +0x2c up to 2) the large motor follows its size (+0x30, 8.8).
RUMBLE_HOOK(rauly) {
    const auto step = rd<std::uint8_t>(a0, 0x2c);
    const lift_x01 r = RUMBLE_ORIG(rauly);
    if (step <= 2) set_attack(0, (rd<std::int16_t>(a0, 0x30) >> 8) * 192 / 128 + kPs1.rauly_base);
    return r;
}

// Freya (two versions of the same attack): a steady hum while she charges, a stronger one as she strikes, then the large
// motor follows the light (+0x7a, up to 0x1000) as it grows (step +0x20 = 6, with the small motor) and fades (7).
lift_x01 freya(void *orig, const unsigned char *charging, RUMBLE_PARAMS) {
    const bool before = *charging != 0;
    lift_x01 r;
    {
        Inside in(In::kFreya);
        r = reinterpret_cast<Fn>(orig)(RUMBLE_ARGS);
    }
    if (!before && *charging != 0) set_attack(0, kPs1.freya_charge);
    else keep_attack();
    return r;
}
RUMBLE_HOOK(freya1) { return freya(g_orig_freya1, &LIFT_DATA_AT(0xc52a18UL), RUMBLE_ARGS); }
RUMBLE_HOOK(freya2) { return freya(g_orig_freya2, &LIFT_DATA_AT(0xc53460UL), RUMBLE_ARGS); }
lift_x01 freya_light(void *orig, RUMBLE_PARAMS) {
    const auto step = rd<std::uint8_t>(a0, 0x20);
    const lift_x01 r = reinterpret_cast<Fn>(orig)(RUMBLE_ARGS);
    const int light = rd<std::int16_t>(a0, 0x7a) / 16;
    if (step == 6) set_attack(1, light - 1);
    else if (step == 7) rd<std::uint8_t>(a0, 0x20) == 7 ? set_attack(0, light) : set_attack(0, 0);
    else keep_attack();
    return r;
}
RUMBLE_HOOK(freya_light1) { return freya_light(g_orig_freya_light1, RUMBLE_ARGS); }
RUMBLE_HOOK(freya_light2) { return freya_light(g_orig_freya_light2, RUMBLE_ARGS); }

// At the first frame, once every function is registered.
void install_hooks() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    RUMBLE_INSTALL(0x4930f4UL, field_setup);
    RUMBLE_INSTALL(0x493150UL, field_process);
    RUMBLE_INSTALL(0x56b918UL, jail);        // Act_AttackJailSp
    RUMBLE_INSTALL(0x56c178UL, jail_hit);    // JailSp_Control
    RUMBLE_INSTALL(0x570560UL, jun);         // Act_JunAttackSp
    RUMBLE_INSTALL(0x571b00UL, jun_hit);     // Draw_JunZanzo
    RUMBLE_INSTALL(0x57976cUL, lucian);      // Act_RusioAttackSp
    RUMBLE_INSTALL(0x5790e4UL, lucian_hit);  // Set_RusioHitMark
    RUMBLE_INSTALL(0x5293bcUL, attack_success);
    RUMBLE_INSTALL(0x508f9cUL, flash);       // Set_FlashObject
    RUMBLE_INSTALL(0x522fb4UL, new_motion);  // Set_NewMotion
    RUMBLE_INSTALL(0x518934UL, multi_se);    // Set_PlayMultiSe
    RUMBLE_INSTALL(0x5e5178UL, wolf);        // set by Set_WolfAttack (as the next three by theirs)
    RUMBLE_INSTALL(0x5ac4ccUL, demon);
    RUMBLE_INSTALL(0x5ac7e8UL, demon2);
    RUMBLE_INSTALL(0x5ab320UL, dark_lord);
    RUMBLE_INSTALL(0x5a2edcUL, breath_blood_bane);
    RUMBLE_INSTALL(0x5a4040UL, breath_banshee);
    RUMBLE_INSTALL(0x5b0448UL, breath_dragon_zombie);
    RUMBLE_INSTALL(0x5cf488UL, breath_chimera);
    RUMBLE_INSTALL(0x5d4ddcUL, breath_mando);
    RUMBLE_INSTALL(0x5de618UL, breath_succubus);
    RUMBLE_INSTALL(0x578344UL, rauly);
    RUMBLE_INSTALL(0x56356cUL, freya1);      // Job_FrayAttackSp
    RUMBLE_INSTALL(0x5ba604UL, freya2);      // Job_Fray2AttackSp
    RUMBLE_INSTALL(0x563d94UL, freya_light1);
    RUMBLE_INSTALL(0x5bad28UL, freya_light2);
}

// ---- the motors ----------------------------------------------------------------------------------------------------

// The motors as the game has them now.
Motors read_motors(Clock::time_point now) {
    Motors m;
    if (valkyrie_movie_playing()) return m;
    if (!valkyrie_battle_fighting()) {
        if (now - g_field_seen > kStale) return m;  // no longer counting: a menu, or the map was left
        return g_field;
    }
    auto *slot = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac3850));
    auto *b = slot != nullptr ? *reinterpret_cast<unsigned char **>(slot) : nullptr;
    if (b == nullptr) return m;
    std::int32_t phase;
    std::memcpy(&phase, b + kPhase, 4);
    if (phase < 2 || phase > 7) return m;
    m = {b[kMotors], b[kMotors + 1]};
    if (now - g_attack_seen > kStale) g_attack = {};
    m.small = std::max(m.small, g_attack.small);
    m.large = std::max(m.large, g_attack.large);
    return m;
}

}  // namespace

// 0-100; 0 is off.
int valkyrie_rumble_intensity() {
    int v = 100;
    vp_settings_int(kKey, &v);
    return std::clamp(v, 0, 100);
}

// From the Settings screen: saved, with a short pulse so the player feels what was picked.
void valkyrie_set_rumble_intensity(int percent) {
    vp_settings_set_int(kKey, std::clamp(percent, 0, 100));
    host_window_allow_rumble();
    g_preview_until = Clock::now() + milliseconds(300);
}

// Every frame, after the game's (lift/vp_settings_game_port.cpp).
void valkyrie_rumble_frame() {
    static const bool trace = std::getenv("VALKYRIE_TRACE_RUMBLE") != nullptr;
    static Motors last;
    static Clock::time_point changed = Clock::now();
    install_hooks();
    const auto now = Clock::now();

    Motors m = read_motors(now);
    if (m.small != last.small || m.large != last.large) {
        if (trace) {
            std::fprintf(stderr, "rumble: small %d large %d (after %ld ms)\n", m.small, m.large,
                         static_cast<long>(std::chrono::duration_cast<milliseconds>(now - changed).count()));
        }
        last = m;
        changed = now;
    }
    if (now - changed > kStuck) m = {};

    float low = static_cast<float>(m.large) / 255.0f, high = m.small != 0 ? kSmallLevel : 0.0f;
    if (now < g_preview_until) low = std::max(low, 0.8f);
    const float level = static_cast<float>(valkyrie_rumble_intensity()) / 100.0f;
    host_window_rumble(low * level, high * level);
}
