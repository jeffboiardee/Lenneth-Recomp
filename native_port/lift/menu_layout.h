// Menu layout overrides: move or hide a menu's touch buttons (CSprSSBP::StInfoSSAE) after its converted init has
// bound them. Used by lift/title_menu_layout_port.cpp and lift/option_menu_layout_port.cpp.
//
// StInfoSSAE fields used: +0x05 touch bound, +0x06 active, +0x08 radius (0 = rectangle), +0x3c/+0x40 and +0x48/+0x4c
// position (both written by StInfoSSAE::SetPos, ELF 0x2e5d8c), +0x70/+0x74 and +0x7c/+0x80 rectangle corners
// relative to the position, +0xa1 drawn (StInfoSSAE::SetDisp, ELF 0x2e7670).
// Positions are screen pixels with y growing downwards (1280x720).
#pragma once

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace menu_layout {

// A button is found by its original centre; it moves to (x_to, y_to), or is hidden when x_to < 0.
struct Move {
    const char *name;
    float x_from, y_from;
    float x_to, y_to;
};

template <typename T>
inline T rd(const unsigned char *p, unsigned long off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

template <typename T>
inline void wr(unsigned char *p, unsigned long off, T v) {
    std::memcpy(p + off, &v, sizeof v);
}

// The button's centre as navigation sees it (lift/pad_nav_port.cpp record_button).
inline void centre(const unsigned char *b, float *cx, float *cy) {
    const float px = rd<float>(b, 0x48), py = rd<float>(b, 0x4c);
    if (rd<float>(b, 0x8) != 0.0f) {
        *cx = px;
        *cy = py;
        return;
    }
    *cx = px + (rd<float>(b, 0x70) + rd<float>(b, 0x7c)) / 2;
    *cy = py + (rd<float>(b, 0x74) + rd<float>(b, 0x80)) / 2;
}

// buttons: the menu's StInfoSSAE* array; VALKYRIE_MENU_LAYOUT_TRACE logs every button found.
template <unsigned long N>
inline void apply(const char *menu, unsigned char **buttons, int count, const Move (&moves)[N]) {
    static const bool trace = std::getenv("VALKYRIE_MENU_LAYOUT_TRACE") != nullptr;
    for (int i = 0; i < count; ++i) {
        unsigned char *b = buttons[i];
        if (b == nullptr) continue;
        float cx = 0, cy = 0;
        centre(b, &cx, &cy);
        if (trace) {
            std::fprintf(stderr, "menu layout %s: button %d at (%.0f, %.0f) touch %d drawn %d\n", menu, i, cx, cy, b[5],
                         b[0xa1]);
        }
        for (const Move &m : moves) {
            if (std::fabs(cx - m.x_from) > 20.0f || std::fabs(cy - m.y_from) > 20.0f) continue;
            if (m.x_to < 0) {
                b[0x5] = 0;
                b[0x6] = 0;
                b[0xa1] = 0;
            } else {
                const float x = rd<float>(b, 0x48) + (m.x_to - m.x_from);
                const float y = rd<float>(b, 0x4c) + (m.y_to - m.y_from);
                wr<float>(b, 0x3c, x);
                wr<float>(b, 0x40, y);
                wr<float>(b, 0x48, x);
                wr<float>(b, 0x4c, y);
            }
            break;
        }
    }
}

}  // namespace menu_layout
