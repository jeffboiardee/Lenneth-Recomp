// Scrolling lists (ScrollModule) for desktop play:
//  - keyboard/controller focus moving to a button of a list that lies outside the list's visible band scrolls the
//    list so the button shows (lift/pad_nav_port.cpp calls scroll_nav_reveal);
//  - the mouse wheel scrolls the list under the pointer (src/host_window.cpp -> valkyrie_scroll_wheel).
// The Settings list has its own reveal (lift/settings_menu_port.cpp); the wheel covers it too.
//
// ScrollModule::update (ELF 0x3b5280, generated/0x4b5280.c) and its destructor (ELF 0x3b40c0, generated/0x4b40c0.c)
// are compiled here under other names and wrapped: a list is known from its first update until it is destroyed, and a
// scroll is applied from inside its own update, before the game's.
//
// ScrollModule fields used: +0x48 / +0x50 its buttons (std::vector<StInfoSSAE*>, from addButton), +0xbc centre x,
// +0xc0 centre y (GL, up: 719 - screen y), +0xc4 width, +0xc8 height, +0xdc scroll value (0 = top), +0xe0 its maximum,
// +0xfe held by a touch drag (moveFunc ignores a scroll then).
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/image_lib_stubs.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace scroll_nav_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace scroll_nav_generated
#define lift_fn_register scroll_nav_generated::no_register
#define ScrollModule_update ScrollModule_update_generated
#include "native_port/lift/generated/0x4b5280.c"
#undef ScrollModule_update
#define ScrollModule_dtor ScrollModule_dtor_generated
#include "native_port/lift/generated/0x4b40c0.c"
#undef ScrollModule_dtor
#undef lift_fn_register

namespace {

constexpr float kWheelStep = 64.0f;     // list pixels per wheel notch
constexpr float kRevealMargin = 16.0f;  // a revealed button clears the band's edge by this much

struct List {
    unsigned char *self;
    bool reveal;  // a reveal waits to be applied, to this scroll value
    float reveal_to;
};
std::vector<List> g_lists;  // lists updated at least once and not destroyed

float g_wheel = 0;             // wheel notches waiting (positive: towards the end of the list)
float g_stick = 0;             // right-stick notches waiting, for the first scrollable list updated this frame
float g_wheel_x = 0, g_wheel_y = 0;  // where the pointer was, in the game's 1280x720 area (y down)

template <typename T>
T rd(const unsigned char *p, unsigned long off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

bool trace() {
    static const bool on = std::getenv("VALKYRIE_SCROLL_TRACE") != nullptr;
    return on;
}

List *find(const unsigned char *self) {
    for (List &l : g_lists) {
        if (l.self == self) return &l;
    }
    return nullptr;
}

// Visible band in screen units (y down).
float band_top(const unsigned char *s) { return 719.0f - rd<float>(s, 0xc0) - rd<float>(s, 0xc8) / 2; }
float band_bottom(const unsigned char *s) { return 719.0f - rd<float>(s, 0xc0) + rd<float>(s, 0xc8) / 2; }

bool inside(const unsigned char *s, float x, float y) {
    const float cx = rd<float>(s, 0xbc), w = rd<float>(s, 0xc4);
    return x >= cx - w / 2 && x <= cx + w / 2 && y >= band_top(s) && y <= band_bottom(s);
}

bool holds(const unsigned char *s, const void *ssae) {
    auto *const *b = rd<void *const *>(s, 0x48);
    auto *const *e = rd<void *const *>(s, 0x50);
    for (; b != nullptr && b < e; ++b) {
        if (*b == ssae) return true;
    }
    return false;
}

// Scrolls s to `to` (clamped to the list), from inside its update.
void scroll_to(unsigned char *s, float to) {
    const float max = rd<float>(s, 0xe0);
    to = to < 0 ? 0 : to > max ? max : to;
    const float now = rd<float>(s, 0xdc);
    if (to == now) return;
    if (trace()) std::fprintf(stderr, "scroll: %p %.1f -> %.1f (max %.1f)\n", static_cast<void *>(s), now, to, max);
    ScrollModule_moveFunc(reinterpret_cast<ScrollModule *>(s), to - now);
    ScrollModule_registPos(reinterpret_cast<ScrollModule *>(s));
}

}  // namespace

void ScrollModule_update(ScrollModule *self) {
    auto *s = reinterpret_cast<unsigned char *>(self);
    List *l = find(s);
    if (l == nullptr) {
        g_lists.push_back(List{s, false, 0});
        l = &g_lists.back();
    }
    if (s[0xfe] == 0) {  // not held by a drag
        if (l->reveal) {
            l->reveal = false;
            scroll_to(s, l->reveal_to);
        }
        if (g_wheel != 0 && rd<float>(s, 0xe0) > 0 && inside(s, g_wheel_x, g_wheel_y)) {
            scroll_to(s, rd<float>(s, 0xdc) + g_wheel * kWheelStep);
            g_wheel = 0;
        }
        if (g_stick != 0 && rd<float>(s, 0xe0) > 0) {
            scroll_to(s, rd<float>(s, 0xdc) + g_stick * kWheelStep);
            g_stick = 0;
        }
    }
    ScrollModule_update_generated(self);
}

void ScrollModule_dtor(ScrollModule *self) {
    auto *s = reinterpret_cast<unsigned char *>(self);
    for (auto it = g_lists.begin(); it != g_lists.end(); ++it) {
        if (it->self == s) {
            g_lists.erase(it);
            break;
        }
    }
    ScrollModule_dtor_generated(self);
}

namespace {
lift_x01 scroll_nav_dtor(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                         uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                         double d7) {
    auto *s = reinterpret_cast<unsigned char *>(a0);
    for (auto it = g_lists.begin(); it != g_lists.end(); ++it) {
        if (it->self == s) {
            g_lists.erase(it);
            break;
        }
    }
    return asm_3b40c0(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}
}  // namespace

// Focus moved to ssae, drawn centred at screen y cy with height h: when a list holds it and it lies outside the list's
// band, the list scrolls (at its next update) so it shows. True when a list holds it.
bool scroll_nav_reveal(const void *ssae, float cy, float h) {
    for (List &l : g_lists) {
        if (!holds(l.self, ssae)) continue;
        const float top = band_top(l.self) + kRevealMargin, bottom = band_bottom(l.self) - kRevealMargin;
        float delta = 0;
        if (cy + h / 2 > bottom) delta = cy + h / 2 - bottom;
        if (cy - h / 2 < top) delta = cy - h / 2 - top;
        if (delta != 0) {
            l.reveal_to = rd<float>(l.self, 0xdc) + delta;
            l.reveal = true;
            if (trace()) std::fprintf(stderr, "scroll: reveal cy %.0f h %.0f by %.0f\n", cy, h, delta);
        }
        return true;
    }
    return false;
}

// Host mouse wheel: notches (positive = towards the end of the list, i.e. wheel turned down) with the pointer at
// (x, y), fractions of the window (0..1, y down).
void valkyrie_scroll_wheel(float x, float y, float notches) {
    g_wheel += notches;
    // The 1280x720 game area sits inside the display (Lib_Display's size) at gameViewOffsetX / gameViewOffsetYForRev
    // (from the top) when the screen is not 16:9; both are 0 at 16:9 (Lib_GameManager::setGameViewMode).
    const auto f32 = [](unsigned long vaddr) { return *reinterpret_cast<const float *>(&LIFT_DATA_AT(vaddr)); };
    g_wheel_x = x * f32(0xb23518) - f32(0xb1bfb8);
    g_wheel_y = y * f32(0xb2351c) - f32(0xb1bfc0);
    if (trace()) std::fprintf(stderr, "scroll: wheel %.2f at (%.0f, %.0f), %zu lists\n", notches, g_wheel_x, g_wheel_y,
                              g_lists.size());
    // Not over a list (or no list): dropped at the next frame by valkyrie_scroll_frame.
}

// Once per frame after the game's update: a wheel turn no list took is dropped.
// Controller right stick (src/host_window.cpp): notches for this frame, applied to the first scrollable list.
void valkyrie_scroll_stick(float notches) { g_stick += notches; }

void valkyrie_scroll_frame() {
    g_wheel = 0;
    g_stick = 0;
}

static lift_fn_register lift_reg_scroll_nav_update(0x3b5280UL, reinterpret_cast<void *>(
                                                                    static_cast<void (*)(ScrollModule *)>(&ScrollModule_update)));
static lift_fn_register lift_reg_scroll_nav_dtor(0x3b40c0UL, reinterpret_cast<void *>(&scroll_nav_dtor));
