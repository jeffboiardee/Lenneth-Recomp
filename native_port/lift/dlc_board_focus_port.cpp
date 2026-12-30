// Extras (CMenuDLC) rows: while the keys or a controller are in use, each row (CDLCBoard: its switch +0x68, board
// +0x70 and badge +0x78, all StInfoSSAE buttons) is drawn at half opacity unless the focused button is one of its own,
// so the focused row stands out. With touch or the mouse the rows stay opaque.
//
// CDLCBoard::Action (ELF 0x337380), which the menu calls for every row each frame, is wrapped: its translation
// (generated/0x437380.c, excluded in CMakeLists.txt) is compiled here and runs first. The alpha is StInfoSSAE +0x6f (as SetAlpha, ELF 0x2e7548, writes
// it), which CSprSSBP::drawSprites passes to the SpriteStudio player.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace dlc_board_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace dlc_board_generated
#define lift_fn_register dlc_board_generated::no_register
#include "native_port/lift/generated/0x437380.c"
#undef lift_fn_register

const void *valkyrie_pad_nav_focus_if_active();
unsigned char *valkyrie_slider_of_board(const void *board);  // lift/camp_settings_menu_port.cpp

namespace {

constexpr unsigned char kDimAlpha = 0x80;

void cdlc_board_dim(unsigned char *self) {
    const void *focus = valkyrie_pad_nav_focus_if_active();
    unsigned char *parts[4] = {};
    bool mine = false;
    parts[3] = valkyrie_slider_of_board(self);  // a multiplier row's bar
    for (int i = 0; i < 4; ++i) {
        if (i < 3) std::memcpy(&parts[i], self + 0x68 + 8 * i, 8);
        mine = mine || (parts[i] != nullptr && parts[i] == focus);
    }
    // Dimmed only while navigating by key / controller (a focus exists somewhere on the screen).
    const unsigned char alpha = focus == nullptr || mine ? 0xff : kDimAlpha;
    for (unsigned char *p : parts) {
        if (p != nullptr) p[0x6f] = alpha;
    }
    static const bool trace = std::getenv("VALKYRIE_TRACE_DLCROW") != nullptr;
    if (trace) std::fprintf(stderr, "dlcrow %p focus %p alpha %u\n", static_cast<void *>(self), focus, alpha);
}

lift_x01 cdlc_board_action(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                           uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                           double d7) {
    const lift_x01 r = asm_337380(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    cdlc_board_dim(reinterpret_cast<unsigned char *>(a0));
    return r;
}

}  // namespace

static lift_fn_register lift_reg_cdlc_board_action(0x337380UL, reinterpret_cast<void *>(&cdlc_board_action));
