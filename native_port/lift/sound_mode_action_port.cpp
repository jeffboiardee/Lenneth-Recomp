// CMenuLibSound::Action (ELF 0x329848, generated/0x429848.c) compiled here under its own name and wrapped, to pace the
// track arrows. The original steps a track on every 6th call while an arrow is touched (+0x128 / +0x130 count the calls,
// +0x12c / +0x134 note that the touch stepped, so its release does not step again), and once on release otherwise. The
// menus run Action twice per frame here, so a plain click (5-6 frames) stepped two tracks. Now a touch steps once on
// release, and holding an arrow (finger, mouse, or Left/Right through lift/pad_nav_port.cpp) repeats after kDelay calls,
// every kRepeat calls.
// CMenuLibSound fields used: +0x118 next arrow, +0x120 previous arrow (StInfoSSAE*, +0xe touched), +0x144 track,
// +0x150 play state (0 stopped, 1 paused, 2 playing).
#include "native_port/lift/fn_table.h"

#include <cstdio>

namespace sound_mode_action_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace sound_mode_action_generated
#define lift_fn_register sound_mode_action_generated::no_register
#include "native_port/lift/generated/0x429848.c"
#undef lift_fn_register

namespace {
constexpr int kDelay = 48;   // calls (two per frame): 0.4 s before a held arrow repeats
constexpr int kRepeat = 14;  // then a track every 0.12 s

struct Arrow {
    unsigned long ssae, counter, stepped;
};
constexpr Arrow kArrows[2] = {{0x118, 0x128, 0x12c}, {0x120, 0x130, 0x134}};
int g_hold[2] = {0, 0};

// The panel's text labels (StInfoSSAE at menu +0xc0): 1 is the track title between the arrows, 2 the title of the song
// playing, in the lower panel, which repeats it. Label 2 is kept at opacity 0: CSprSSBP::drawSprites multiplies every
// label's alpha by the top byte of the label's own ARGB each frame (entries of 0x50 bytes from +0x8d8, ARGB at +0x30).
void hide_playing_title(const unsigned char *menu) {
    constexpr int kPlayingTitle = 2;
    unsigned char *panel;
    std::memcpy(&panel, menu + 0xc0, sizeof panel);
    if (panel == nullptr) return;
    std::int32_t labels;
    std::memcpy(&labels, panel + 0x30d0, sizeof labels);
    if (labels > kPlayingTitle) panel[0x8d8 + kPlayingTitle * 0x50 + 0x33] = 0;
}

lift_x01 sound_mode_action(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                           uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                           double d7) {
    auto *m = reinterpret_cast<unsigned char *>(a0);
    hide_playing_title(m);
    for (int k = 0; k < 2; ++k) {
        unsigned char *s;
        std::memcpy(&s, m + kArrows[k].ssae, sizeof s);
        const bool touched = s != nullptr && s[0xe] != 0;
        g_hold[k] = touched ? g_hold[k] + 1 : 0;
        if (!touched) continue;
        const bool step = g_hold[k] >= kDelay && (g_hold[k] - kDelay) % kRepeat == 0;
        const std::int32_t counter = step ? 5 : 0;  // the original steps when the count it reads is 5 or more
        std::memcpy(m + kArrows[k].counter, &counter, sizeof counter);
    }
    std::int32_t before, after;
    std::memcpy(&before, m + 0x144, 4);
    const lift_x01 r = asm_329848(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    std::memcpy(&after, m + 0x144, 4);
    static const bool trace = std::getenv("VALKYRIE_NAV_TRACE") != nullptr;
    if (trace && after != before) std::fprintf(stderr, "sound mode: track %d -> %d\n", before, after);
    // A track change while a song plays (+0x150 play state 2 = playing) switches to the new track from its start:
    // changePlayState(PLAY, track) stops the old one and queues the new one, as the Play button does.
    std::int32_t state;
    std::memcpy(&state, m + 0x150, 4);
    if (after != before && state == 2) {
        if (trace) std::fprintf(stderr, "sound mode: playing track %d\n", after);
        lift_fcall(0x3294e4UL, a0, 2, static_cast<std::uint64_t>(static_cast<std::uint32_t>(after)));
    }
    return r;
}
}  // namespace

static lift_fn_register lift_reg_sound_mode_action(0x329848UL, reinterpret_cast<void *>(&sound_mode_action));

