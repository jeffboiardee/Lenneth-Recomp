// Sound Mode (CMenuLibSound) keyboard/controller support: Left / Right while one of its track arrows is focused presses
// that arrow (previous / next track), through the hook sound_mode_nav_arrow in lift/pad_nav_port.cpp.
//
// The constructor (ELF 0x328d60, generated/0x428d60.c) is compiled here under its own name and wrapped, so the screen
// is known while it exists; lift/sound_mode_nav_dtor_port.cpp does the same for the destructor (ELF 0x3296c4).
// CMenuLibSound fields used: +0x118 StInfoSSAE* next-track arrow, +0x120 previous-track arrow, +0xe8 Play, +0xf0
// Pause. With a controller the screen opens with Play focused.
#include "native_port/lift/fn_table.h"

#include <cstdio>

namespace sound_mode_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace sound_mode_generated
#define lift_fn_register sound_mode_generated::no_register
#include "native_port/lift/generated/0x428d60.c"
#undef lift_fn_register

namespace {
unsigned char *g_sound = nullptr;  // the live CMenuLibSound, or null
bool g_default_pending = false;    // the screen just opened: navigation focuses Play (sound_mode_nav_default)

void *field(unsigned long off) {
    void *p;
    std::memcpy(&p, g_sound + off, sizeof p);
    return p;
}

lift_x01 sound_mode_ctor(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                         uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                         double d7) {
    const lift_x01 r = asm_328d60(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    g_sound = reinterpret_cast<unsigned char *>(a0);
    g_default_pending = true;
    return r;
}
}  // namespace

// From the destructor wrapper.
void sound_mode_nav_gone(const void *menu) {
    if (menu == g_sound) {
        g_sound = nullptr;
        g_default_pending = false;
    }
}

// The button to focus when the screen opens (with a controller): Play (+0xe8; its release calls changePlayState), or
// Pause (+0xf0), which takes its place while a track plays (+0xa1 drawn). Null once taken.
const void *sound_mode_nav_default() {
    if (g_sound == nullptr || !g_default_pending) return nullptr;
    auto *play = static_cast<unsigned char *>(field(0xe8));
    auto *pause = static_cast<unsigned char *>(field(0xf0));
    if (play != nullptr && play[0xa1] != 0) return play;
    return pause != nullptr ? pause : play;
}
void sound_mode_nav_default_taken() { g_default_pending = false; }

// Left (dir 3) / Right (dir 4) with ssae focused: true when it is the matching track arrow, to be pressed.
bool sound_mode_nav_arrow(const void *ssae, int dir) {
    if (g_sound == nullptr || ssae == nullptr) return false;
    if (std::getenv("VALKYRIE_NAV_TRACE") != nullptr) {
        std::int32_t song;
        std::memcpy(&song, g_sound + 0x144, sizeof song);
        std::fprintf(stderr, "sound mode: side %d on %p (next %p prev %p), song %d\n", dir, ssae, field(0x118),
                     field(0x120), song);
    }
    return (dir == 4 && ssae == field(0x118)) || (dir == 3 && ssae == field(0x120));
}

// Sound Mode's previous (side -1) / next (side 1) track arrow while the screen is up, else null: L1 / L2 and R1 / R2
// tap it (src/game_main.cpp, through valkyrie_pad_nav_sound_arrow).
const void *sound_mode_nav_track_arrow(int side) {
    if (g_sound == nullptr) return nullptr;
    return field(side < 0 ? 0x120 : 0x118);
}

static lift_fn_register lift_reg_sound_mode_ctor(0x328d60UL, reinterpret_cast<void *>(&sound_mode_ctor));
