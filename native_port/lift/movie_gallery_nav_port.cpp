// Movie Gallery (CMenuLibMovie) keyboard/controller support: while navigating, the focused movie tile is drawn at full
// opacity and the others fade to half (hook movie_gallery_nav_focus, called by lift/pad_nav_port.cpp every cursor
// update); all are opaque again when navigation stops.
//
// The constructor (ELF 0x32fd40, generated/0x42fd40.c) is compiled here under its own name and wrapped, so the screen
// is known while it exists; lift/movie_gallery_nav_dtor_port.cpp does the same for the destructor (ELF 0x330190).
// CMenuLibMovie fields used: +0x80 + 8*i StInfoSSAE* movie tile i (12).
#include "native_port/lift/fn_table.h"

#include <cmath>

namespace movie_gallery_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace movie_gallery_generated
#define lift_fn_register movie_gallery_generated::no_register
#include "native_port/lift/generated/0x42fd40.c"
#undef lift_fn_register

namespace {
constexpr int kTiles = 12;
constexpr float kFadeStep = 0.04f;  // per cursor update (two per frame): about 0.2 s from half to full

unsigned char *g_movie = nullptr;  // the live CMenuLibMovie, or null
float g_fade[kTiles];              // opacity of each tile

unsigned char *tile(int i) {
    unsigned char *p;
    std::memcpy(&p, g_movie + 0x80 + 8 * i, sizeof p);
    return p;
}

lift_x01 movie_gallery_ctor(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                            uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                            double d7) {
    const lift_x01 r = asm_32fd40(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    g_movie = reinterpret_cast<unsigned char *>(a0);
    for (float &a : g_fade) a = 1;
    return r;
}
}  // namespace

// From the destructor wrapper.
void movie_gallery_nav_gone(const void *menu) {
    if (menu == g_movie) g_movie = nullptr;
}

// Every cursor update with the navigation's focus (null when the keyboard/controller is not in use).
void movie_gallery_nav_focus(const void *focus) {
    if (g_movie == nullptr) return;
    if (focus == nullptr) {  // not navigating: left to the game once all are opaque again
        bool faded = false;
        for (float a : g_fade) faded = faded || a < 1;
        if (!faded) return;
    }
    for (int i = 0; i < kTiles; ++i) {
        unsigned char *t = tile(i);
        if (t == nullptr) continue;
        const float target = focus == nullptr || t == focus ? 1.0f : 0.5f;
        float &a = g_fade[i];
        a = a < target ? std::fmin(a + kFadeStep, target) : std::fmax(a - kFadeStep, target);
        t[0x6f] = static_cast<unsigned char>(255.0f * a + 0.5f);  // StInfoSSAE alpha, as SetAlpha stores it
    }
}

static lift_fn_register lift_reg_movie_gallery_ctor(0x32fd40UL, reinterpret_cast<void *>(&movie_gallery_ctor));
