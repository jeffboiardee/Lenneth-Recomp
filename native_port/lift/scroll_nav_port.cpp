// Scrolling lists (ScrollModule) for desktop play:
//  - keyboard/controller focus moving to a button of a list that lies outside the list's visible band scrolls the
//    list so the button shows (lift/pad_nav_port.cpp calls scroll_nav_reveal);
//  - the mouse wheel scrolls the list under the pointer (src/host_window.cpp -> valkyrie_scroll_wheel), the right
//    stick the first scrollable list (valkyrie_scroll_stick);
//  - after the player scrolls a list (wheel, stick, touch drag), the next navigation key focuses the first button
//    in view instead of stepping from one scrolled out of it (scroll_nav_first_visible_pending, from pad_nav).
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
constexpr float kPageSpeed = 10.0f;     // list pixels per frame while Up / Down is held on a page
constexpr float kRevealMargin = 16.0f;  // a revealed button clears the band's edge by this much

struct List {
    unsigned char *self;
    bool reveal;  // a reveal waits to be applied, to this scroll value
    float reveal_to;
    bool dragging = false;       // a touch drag (or its glide after release) is moving the list
    bool user_scrolled = false;  // the player scrolled it since the last navigation key
    bool updated = false;        // updated since the last valkyrie_scroll_frame
    bool live = false;           // was updated during the last frame, i.e. is on screen and takes input
};

}  // namespace
const void *settings_nav_list_of(const void *ssae);
namespace {
const void *settings_nav_list_of_ext(const void *ssae) { return settings_nav_list_of(ssae); }
std::vector<List> g_lists;  // lists updated at least once and not destroyed

float g_wheel = 0;             // wheel notches waiting (positive: towards the end of the list)
float g_stick = 0;             // right-stick notches waiting, for the first scrollable list updated this frame

// Up / Down on a page of pictures (Tips): the direction held, and how much of the first step is still to be scrolled (a
// short tap moves a whole wheel notch, holding keeps going).
int g_page_held = 0;       // -1 up, 1 down, 0 released
int g_page_dir = 0;        // the direction of the last press
float g_page_left = 0;     // list pixels left of the first step
bool g_page_moved = false;  // moved already this frame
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

// A list of recycled rows (the camp item lists): ScrollModule +0xa0 is its LoopScrollAttachment (ELF 0x3b4f2c
// createLoopScrollAttachment), which keeps the scroll itself: +0x8 / +0x10 its row buttons (vector<StInfoSSAE*>,
// addButton 0x3b6104), +0x20 the row pitch, +0x38 the maximum scroll (int; +0x8c is added past it when it is 1 or
// more), +0x50 the scroll value (LoopScrollAttachment::update, 0x3b5b4c, adds the frame's delta and recycles rows).
unsigned char *loop_of(const unsigned char *s) { return rd<unsigned char *>(s, 0xa0); }

float loop_max(const unsigned char *a) {
    const int m = rd<int>(a, 0x38);
    return m < 1 ? 0.0f : static_cast<float>(m) + rd<float>(a, 0x8c);
}

bool scrollable(const unsigned char *s) {
    const unsigned char *a = loop_of(s);
    return a != nullptr ? loop_max(a) > 0 : rd<float>(s, 0xe0) > 0;
}

// Moves a recycled-row list by delta (clamped), from inside its ScrollModule's update; false when it cannot move.
bool loop_scroll(unsigned char *s, float delta) {
    unsigned char *a = loop_of(s);
    if (a == nullptr) return false;
    const float now = rd<float>(a, 0x50), max = loop_max(a);
    float to = now + delta;
    to = to < 0 ? 0 : to > max ? max : to;
    if (to == now) return false;
    if (trace()) std::fprintf(stderr, "scroll: loop %p %.1f -> %.1f (max %.1f)\n", static_cast<void *>(a), now, to, max);
    // As ScrollModule::update applies a drag: the attachment takes the delta (and recycles its rows), then moveFunc
    // moves the sprites.
    const float d = to - now;
    reinterpret_cast<void (*)(void *, float)>(lift_resolve(0x3b5b4cUL))(a, d);
    ScrollModule_moveFunc(reinterpret_cast<ScrollModule *>(s), d);
    return true;
}

bool holds(const unsigned char *s, const void *ssae) {
    auto *const *b = rd<void *const *>(s, 0x48);
    auto *const *e = rd<void *const *>(s, 0x50);
    for (; b != nullptr && b < e; ++b) {
        if (*b == ssae) return true;
    }
    if (const unsigned char *a = loop_of(s)) {
        b = rd<void *const *>(a, 0x8);
        e = rd<void *const *>(a, 0x10);
        for (; b != nullptr && b < e; ++b) {
            if (*b == ssae) return true;
        }
    }
    return false;
}

// A scrollable list of sprites without buttons: a page to read, as in Tips. (Settings' rows are not in its button list,
// but it has no sprites either.)
bool is_page(const unsigned char *s) {
    return rd<float>(s, 0xe0) > 0 && rd<void *>(s, 0x48) == rd<void *>(s, 0x50) &&
           rd<void *>(s, 0x60) != rd<void *>(s, 0x68);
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
    l->updated = true;
    if (s[0xfe] == 0) {  // not held by a drag
        if ((g_page_held != 0 || g_page_left > 0) && !g_page_moved && is_page(s)) {
            const float step = g_page_held != 0 || g_page_left > kPageSpeed ? kPageSpeed : g_page_left;
            scroll_to(s, rd<float>(s, 0xdc) + g_page_dir * step);
            g_page_left = g_page_left > step ? g_page_left - step : 0;
            g_page_moved = true;
            l->user_scrolled = true;
        }
        const bool loop = loop_of(s) != nullptr;
        if (l->reveal) {
            l->reveal = false;
            if (loop) loop_scroll(s, l->reveal_to);  // a delta for recycled rows
            else scroll_to(s, l->reveal_to);
        }
        if (g_wheel != 0 && scrollable(s) && inside(s, g_wheel_x, g_wheel_y)) {
            if (loop) loop_scroll(s, g_wheel * kWheelStep);
            else scroll_to(s, rd<float>(s, 0xdc) + g_wheel * kWheelStep);
            g_wheel = 0;
            l->user_scrolled = true;
        }
        if (g_stick != 0 && scrollable(s)) {
            if (loop) loop_scroll(s, g_stick * kWheelStep);
            else scroll_to(s, rd<float>(s, 0xdc) + g_stick * kWheelStep);
            g_stick = 0;
            l->user_scrolled = true;
        }
    }
    const float before = rd<float>(s, 0xdc);
    ScrollModule_update_generated(self);
    // A drag, and the glide after it, count as the player's scroll until the list comes to rest.
    l = find(s);
    if (l != nullptr) {
        const bool moved = rd<float>(s, 0xdc) != before;
        if (s[0xfe] != 0 && moved) l->dragging = true;
        if (l->dragging && moved) l->user_scrolled = true;
        if (s[0xfe] == 0 && !moved) l->dragging = false;
    }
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

// The list holding ssae (its own buttons, or the Settings rows), or null.
static List *list_of(const void *ssae) {
    if (ssae == nullptr) return nullptr;
    const void *settings = settings_nav_list_of_ext(ssae);
    for (List &l : g_lists) {
        if (l.self == settings || holds(l.self, ssae)) return &l;
    }
    return nullptr;
}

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
            l.reveal_to = loop_of(l.self) != nullptr ? delta : rd<float>(l.self, 0xdc) + delta;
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
    g_page_moved = false;
    bool page = false;
    for (List &l : g_lists) {
        l.live = l.updated;
        l.updated = false;
        page = page || (l.live && is_page(l.self));
    }
    if (!page) {  // the page was closed with the key down
        g_page_held = 0;
        g_page_left = 0;
    }
}

// Up (-1) / Down (1) pressed: when a page is on screen it scrolls for as long as the key is held, and true is returned.
bool valkyrie_scroll_page_press(int dir) {
    for (const List &l : g_lists) {
        if (!l.live || !is_page(l.self)) continue;
        g_page_held = g_page_dir = dir;
        g_page_left = kWheelStep;
        return true;
    }
    return false;
}

void valkyrie_scroll_page_release(int dir) {
    if (g_page_held == dir) g_page_held = 0;
}

static lift_fn_register lift_reg_scroll_nav_update(0x3b5280UL, reinterpret_cast<void *>(
                                                                    static_cast<void (*)(ScrollModule *)>(&ScrollModule_update)));
static lift_fn_register lift_reg_scroll_nav_dtor(0x3b40c0UL, reinterpret_cast<void *>(&scroll_nav_dtor));

// A navigation key is about to move the focus from `focus`: when the player has scrolled its list since the last
// key, fills the list's visible band (screen units, y down, less the reveal margin) and returns true; the mark is
// cleared either way. lift/pad_nav_port.cpp then focuses the first button inside the band if `focus` is outside it.
bool scroll_nav_first_visible_pending(const void *focus, float *top, float *bottom, float *left, float *right) {
    List *l = list_of(focus);
    for (List &other : g_lists) {
        if (&other != l) other.user_scrolled = false;
    }
    if (l == nullptr || !l->user_scrolled) return false;
    l->user_scrolled = false;
    const unsigned char *s = l->self;
    *top = band_top(s) + kRevealMargin;
    *bottom = band_bottom(s) - kRevealMargin;
    *left = rd<float>(s, 0xbc) - rd<float>(s, 0xc4) / 2;
    *right = rd<float>(s, 0xbc) + rd<float>(s, 0xc4) / 2;
    return true;
}

// True when a and b belong to the same list.
bool scroll_nav_same_list(const void *a, const void *b) {
    const List *la = list_of(a);
    return la != nullptr && la == list_of(b);
}

// Up (-1) / Down (1) found no button past `ssae` in its list: a list of recycled rows (LoopScrollAttachment) that can
// still scroll that way moves one row at its next update, so the row beyond gets a button. True when it will;
// lift/pad_nav_port.cpp then tries the move again.
bool scroll_nav_loop_step(const void *ssae, int dir, float h) {
    List *l = list_of(ssae);
    if (l == nullptr) return false;
    const unsigned char *a = loop_of(l->self);
    if (a == nullptr) return false;
    const float now = rd<float>(a, 0x50);
    if (dir > 0 ? now >= loop_max(a) : now <= 0) return false;
    float pitch = rd<float>(a, 0x20);
    if (!(pitch > 8.0f && pitch < 400.0f)) pitch = h;
    l->reveal = true;
    l->reveal_to = dir * pitch;
    if (trace()) std::fprintf(stderr, "scroll: loop step %d by %.0f\n", dir, pitch);
    return true;
}
