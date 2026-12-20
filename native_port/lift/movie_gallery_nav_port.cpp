// Movie Gallery (CMenuLibMovie) keyboard/controller support: lift/pad_nav_port.cpp asks movie_gallery_nav_is_tile
// whether a focused button is a movie tile, which it then selects on focus.
//
// The constructor (ELF 0x32fd40, generated/0x42fd40.c) is compiled here under its own name and wrapped, so the screen
// is known while it exists; lift/movie_gallery_nav_dtor_port.cpp does the same for the destructor (ELF 0x330190).
// CMenuLibMovie fields used: +0x80 + 8*i StInfoSSAE* movie tile i (12).
#include "native_port/lift/fn_table.h"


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

unsigned char *g_movie = nullptr;  // the live CMenuLibMovie, or null
bool g_default_pending = false;    // the first tile waits to be focused (and so selected) by default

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
    g_default_pending = true;
    return r;
}
}  // namespace

// From the destructor wrapper.
void movie_gallery_nav_gone(const void *menu) {
    if (menu == g_movie) g_movie = nullptr;
}

// The button navigation should focus by default when the gallery opens (its first tile), until taken; else null.
const void *movie_gallery_nav_default() { return g_movie != nullptr && g_default_pending ? tile(0) : nullptr; }
void movie_gallery_nav_default_taken() { g_default_pending = false; }

// True when ssae is one of the movie tiles: focusing one taps it (selects it: play overlay and title), as a first tap
// does; confirm taps it again, which plays it.
bool movie_gallery_nav_is_tile(const void *ssae) {
    if (g_movie == nullptr || ssae == nullptr) return false;
    for (int i = 0; i < kTiles; ++i) {
        if (tile(i) == ssae) return true;
    }
    return false;
}

static lift_fn_register lift_reg_movie_gallery_ctor(0x32fd40UL, reinterpret_cast<void *>(&movie_gallery_ctor));
