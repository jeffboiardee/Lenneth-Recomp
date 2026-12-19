// Title menu layout override: CMenuTitle::init (ELF 0x33f6f4) runs as converted (generated/0x43f6f4.c, included here
// under another name), then the buttons are moved or hidden per kLayout.
//
// CMenuTitle keeps its 8 buttons (CSprSSBP::StInfoSSAE*) at +0x118 + 8*i. StInfoSSAE fields used:
//   +0x05 touch bound, +0x06 active, +0x3c/+0x40 and +0x48/+0x4c position (both written by StInfoSSAE::SetPos,
//   ELF 0x2e5d8c), +0xa1 drawn (StInfoSSAE::SetDisp, ELF 0x2e7670).
// Positions are screen pixels with y growing downwards (1280x720).
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// The converted init, compiled here without its own registration.
namespace title_menu_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace title_menu_generated
#define lift_fn_register title_menu_generated::no_register
#define CMenuTitle_init CMenuTitle_init_generated
#include "native_port/lift/generated/0x43f6f4.c"
#undef CMenuTitle_init
#undef lift_fn_register

namespace {

// One entry per button to change, found by its original centre x on the bottom row (y 606) or the top row (y 479).
// x_to < 0 hides the button.
struct Move {
    float x_from, y_from;  // original centre
    float x_to;            // new centre x, or -1 to hide
};

// Top row: New Game. Bottom row: Prologue, Collection, Options (Purchase removed), centred like the original row.
constexpr Move kLayout[] = {
    {941.0f, 606.0f, 439.0f},  // Prologue
    {338.0f, 606.0f, 640.0f},  // Collection
    {539.0f, 606.0f, 841.0f},  // Options
    {740.0f, 606.0f, -1.0f},   // Purchase: hidden
};

template <typename T>
T rd(const unsigned char *p, unsigned long off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

template <typename T>
void wr(unsigned char *p, unsigned long off, T v) {
    std::memcpy(p + off, &v, sizeof v);
}

// The button's centre as navigation sees it (lift/pad_nav_port.cpp record_button).
void centre(const unsigned char *b, float *cx, float *cy) {
    const float px = rd<float>(b, 0x48), py = rd<float>(b, 0x4c);
    if (rd<float>(b, 0x8) != 0.0f) {
        *cx = px;
        *cy = py;
        return;
    }
    *cx = px + (rd<float>(b, 0x70) + rd<float>(b, 0x7c)) / 2;
    *cy = py + (rd<float>(b, 0x74) + rd<float>(b, 0x80)) / 2;
}

void apply_layout(unsigned char *menu) {
    static const bool trace = std::getenv("VALKYRIE_TITLE_LAYOUT_TRACE") != nullptr;
    for (int i = 0; i < 8; ++i) {
        unsigned char *b = rd<unsigned char *>(menu, 0x118 + 8 * i);
        if (b == nullptr) continue;
        float cx = 0, cy = 0;
        centre(b, &cx, &cy);
        if (trace) {
            std::fprintf(stderr, "title layout: button %d at (%.0f, %.0f) pos (%.0f, %.0f) touch %d\n", i, cx, cy,
                         rd<float>(b, 0x48), rd<float>(b, 0x4c), b[5]);
        }
        for (const Move &m : kLayout) {
            if (std::fabs(cx - m.x_from) > 20.0f || std::fabs(cy - m.y_from) > 20.0f) continue;
            if (m.x_to < 0) {
                b[0x5] = 0;
                b[0x6] = 0;
                b[0xa1] = 0;
            } else {
                const float dx = m.x_to - m.x_from;
                const float x = rd<float>(b, 0x48) + dx;
                wr<float>(b, 0x3c, x);
                wr<float>(b, 0x48, x);
            }
            break;
        }
    }
}

}  // namespace

void CMenuTitle_init(CMenuTitle *self, int mode) {
    CMenuTitle_init_generated(self, mode);
    apply_layout(reinterpret_cast<unsigned char *>(self));
}

static lift_fn_register lift_reg_title_menu_init(0x33f6f4UL, reinterpret_cast<void *>(&CMenuTitle_init));
