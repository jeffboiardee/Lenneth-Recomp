#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Keyboard and controller navigation for the touch-only menus (docs/pad_navigation.md).
//
// The menus' buttons are CSprSSBP::StInfoSSAE instances that read touches from the CCursor singleton. Navigation drives
// touch slot 0 of CCursor, so the game's own button code plays the press (shrink) animation while a button is focused,
// and the particle effect and the button's action on confirm:
//   - StInfoSSAE::isHit (ELF 0x2e7dcc) is hand-ported below. Besides the original hit test it records every touchable
//     button it is asked about, which gives the list of buttons on screen this frame.
//   - pad_nav_apply_cursor() runs right after CCursor::Action (Lib_SceneManager::update) and, while navigation is
//     active, writes the focused button's centre and the push / trigger / release flags into slot 0.
//   - A real touch or mouse click turns navigation off until the next navigation key.
//
// CCursor layout (0x74 bytes, s_pInstance at GOT 0xac1f68): +0x00/+0x01/+0x02 trigger/release/push for any slot,
// +0x08/+0x0c position for any slot, +0x14 slot count, +0x18+4i / +0x2c+4i slot x / y (5 slots),
// +0x40+i / +0x45+i / +0x4a+i slot trigger / release / push.

#define PTR_s_pInstance_00bc1f68 LIFT_DATA_AT(0xac1f68)

namespace {

constexpr unsigned long kGetMultiTouchPosition = 0x2e80e8UL;

template <typename T>
T rd(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

template <typename T>
void wr(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

struct Button {
    const void *ssae;
    float cx, cy, w, h;
};

std::vector<Button> g_seen;     // buttons isHit was asked about since the last cursor update
std::vector<Button> g_buttons;  // the previous frame's buttons, used for navigation this frame

enum class Phase { Idle, Gap, Press, Hold, Release };

struct Nav {
    bool active = false;
    const void *focus = nullptr;
    Phase phase = Phase::Idle;
    int pending = 0;  // queued action: 1 up, 2 down, 3 left, 4 right, 5 confirm, 6 next, 7 previous
} g_nav;

void record_button(const unsigned char *self) {
    if (self[0x5] == 0 || self[0x6] == 0) return;  // touch not bound, or button inactive
    const float px = rd<float>(self, 0x48), py = rd<float>(self, 0x4c), radius = rd<float>(self, 0x8);
    Button b{self, px, py, 2 * radius, 2 * radius};
    if (radius == 0.0f) {
        const float x1 = rd<float>(self, 0x70), y1 = rd<float>(self, 0x74);
        const float x2 = rd<float>(self, 0x7c), y2 = rd<float>(self, 0x80);
        b = Button{self, px + (x1 + x2) / 2, py + (y1 + y2) / 2, x2 - x1, y2 - y1};
    }
    if (b.w <= 0 || b.h <= 0) return;
    for (const Button &o : g_seen) {
        if (o.ssae == self) return;
    }
    g_seen.push_back(b);
}

// CSprSSBP::StInfoSSAE::isHit(int *touch, int *x, int *y) (ELF 0x2e7dcc): the first of the 5 touch slots inside the
// button's circle (radius at +0x08 around the position at +0x48/+0x4c) or rectangle (corners +0x70/+0x74 and
// +0x7c/+0x80 relative to the position). A button with +0x30fc set only accepts slot 0.
int ssae_is_hit(unsigned char *self, int *touch, int *outX, int *outY) {
    if (self[0x5] == 0) return 0;
    record_button(self);
    const float px = rd<float>(self, 0x48), py = rd<float>(self, 0x4c), radius = rd<float>(self, 0x8);
    for (int i = 0; i < 5; ++i) {
        int x = 0, y = 0;
        lift_fcall(kGetMultiTouchPosition, i, &x, &y);
        if (i != 0 && self[0x30fc] != 0) {
            *outX = 0;
            *outY = 0;
            return 0;
        }
        *outX = x;
        *outY = y;
        *touch = i;
        const float fx = static_cast<float>(x), fy = static_cast<float>(y);
        if (radius != 0.0f) {
            if (std::sqrt((px - fx) * (px - fx) + (py - fy) * (py - fy)) <= radius) return 1;
            continue;
        }
        if (px + rd<float>(self, 0x70) > fx || px + rd<float>(self, 0x7c) < fx) continue;
        if (py + rd<float>(self, 0x74) > fy || py + rd<float>(self, 0x80) < fy) continue;
        return 1;
    }
    return 0;
}

const Button *find(const void *ssae) {
    for (const Button &b : g_buttons) {
        if (b.ssae == ssae) return &b;
    }
    return nullptr;
}

// Screen order: top to bottom, then left to right. Touch y grows downwards (screen pixels), so "top" is the smallest y.
bool before(const Button &a, const Button &b) {
    if (std::fabs(a.cy - b.cy) > 0.5f * std::fmin(a.h, b.h)) return a.cy < b.cy;
    return a.cx < b.cx;
}

const Button *first_button() {
    const Button *best = nullptr;
    for (const Button &b : g_buttons) {
        if (best == nullptr || before(b, *best)) best = &b;
    }
    return best;
}

const Button *step_order(const Button &from, bool forward) {
    const Button *best = nullptr;
    for (const Button &b : g_buttons) {
        if (b.ssae == from.ssae) continue;
        const bool after = forward ? before(from, b) : before(b, from);
        if (!after) continue;
        if (best == nullptr || (forward ? before(b, *best) : before(*best, b))) best = &b;
    }
    if (best != nullptr) return best;
    for (const Button &b : g_buttons) {  // wrap around
        if (best == nullptr || (forward ? before(b, *best) : before(*best, b))) best = &b;
    }
    return best;
}

// Nearest button on the side of a direction, with distance across the axis weighted twice (so a button straight
// ahead beats a closer one off to the side in a grid). Wraps to the farthest button on the other side when nothing lies in that direction.
const Button *step_direction(const Button &from, int dir) {
    const float ux = dir == 3 ? -1.0f : dir == 4 ? 1.0f : 0.0f;
    const float uy = dir == 1 ? -1.0f : dir == 2 ? 1.0f : 0.0f;  // y grows downwards
    const Button *best = nullptr;
    float bestCost = 0;
    for (const Button &b : g_buttons) {
        if (b.ssae == from.ssae) continue;
        const float dx = b.cx - from.cx, dy = b.cy - from.cy;
        const float along = dx * ux + dy * uy;
        const float across = std::fabs(dx * uy - dy * ux);
        if (along <= 0) continue;
        const float cost = along + 2 * across;
        if (best == nullptr || cost < bestCost) {
            best = &b;
            bestCost = cost;
        }
    }
    if (best != nullptr) return best;
    for (const Button &b : g_buttons) {
        if (b.ssae == from.ssae) continue;
        const float dx = b.cx - from.cx, dy = b.cy - from.cy;
        const float along = dx * ux + dy * uy;
        const float across = std::fabs(dx * uy - dy * ux);
        if (along >= 0 || across > -along) continue;
        const float cost = along + 2 * across;  // most negative "along" first: the far side
        if (best == nullptr || cost < bestCost) {
            best = &b;
            bestCost = cost;
        }
    }
    return best;
}

void move_focus(const Button *to) {
    if (to == nullptr || to->ssae == g_nav.focus) return;
    g_nav.focus = to->ssae;
    g_nav.phase = Phase::Gap;  // one frame with no touch, so the old button resets without a release
}

// While the keyboard drives the menus, slots 1-4 are emptied: a stale touch left in one would otherwise match
// another button, which then takes the confirm's "release for any slot" as its own.
void clear_other_slots(unsigned char *cursor) {
    for (int i = 1; i < 5; ++i) {
        wr<std::int32_t>(cursor, 0x18 + 4 * i, -10000);
        wr<std::int32_t>(cursor, 0x2c + 4 * i, -10000);
        cursor[0x40 + i] = cursor[0x45 + i] = cursor[0x4a + i] = 0;
    }
}

void write_slot0(unsigned char *cursor, const Button &b, bool trig, bool push, bool release) {
    const std::int32_t x = static_cast<std::int32_t>(std::lround(b.cx));
    const std::int32_t y = static_cast<std::int32_t>(std::lround(b.cy));
    clear_other_slots(cursor);
    wr<std::int32_t>(cursor, 0x14, 1);
    wr<std::int32_t>(cursor, 0x08, x);
    wr<std::int32_t>(cursor, 0x0c, y);
    wr<std::int32_t>(cursor, 0x18, x);
    wr<std::int32_t>(cursor, 0x2c, y);
    cursor[0x00] = cursor[0x40] = trig ? 1 : 0;
    cursor[0x01] = cursor[0x45] = release ? 1 : 0;
    cursor[0x02] = cursor[0x4a] = push ? 1 : 0;
}

void clear_slot0(unsigned char *cursor) {
    cursor[0x00] = cursor[0x01] = cursor[0x02] = 0;
    cursor[0x40] = cursor[0x45] = cursor[0x4a] = 0;
    wr<std::int32_t>(cursor, 0x18, -10000);
    wr<std::int32_t>(cursor, 0x2c, -10000);
    clear_other_slots(cursor);
}

}  // namespace

// Called by Lib_SceneManager::update right after CCursor::Action.
void pad_nav_apply_cursor() {
    g_buttons.swap(g_seen);
    g_seen.clear();
    if (!g_nav.active) return;
    auto *cursor = *reinterpret_cast<unsigned char **>(lift_load(&PTR_s_pInstance_00bc1f68, 0, 8));
    if (cursor == nullptr) return;

    const Button *focus = find(g_nav.focus);
    const int action = g_nav.pending;
    g_nav.pending = 0;
    if (focus == nullptr) {
        g_nav.focus = nullptr;
        if (action != 0) {
            move_focus(first_button());  // the first key press focuses the first button
            focus = find(g_nav.focus);
        }
    } else if (action >= 1 && action <= 4) {
        move_focus(step_direction(*focus, action));
    } else if (action == 6 || action == 7) {
        move_focus(step_order(*focus, action == 6));
    } else if (action == 5 && (g_nav.phase == Phase::Hold || g_nav.phase == Phase::Press)) {
        g_nav.phase = Phase::Release;
    }
    focus = find(g_nav.focus);
    static const bool trace = std::getenv("VALKYRIE_NAV_TRACE") != nullptr;
    if (trace && action != 0) {
        std::fprintf(stderr, "nav: action %d, %zu buttons, focus %p\n", action, g_buttons.size(), g_nav.focus);
        for (const Button &b : g_buttons) {
            std::fprintf(stderr, "nav:   %c %p centre (%.0f, %.0f) size %.0fx%.0f\n", b.ssae == g_nav.focus ? '*' : ' ',
                         b.ssae, b.cx, b.cy, b.w, b.h);
        }
    }
    if (focus == nullptr) {
        g_nav.phase = Phase::Idle;
        return;
    }
    static const bool trace_state = std::getenv("VALKYRIE_NAV_TRACE_STATE") != nullptr;
    if (trace_state) {
        const unsigned char *s = static_cast<const unsigned char *>(focus->ssae);
        std::fprintf(stderr, "navst: phase %d cnt %d hold %d long %d d %d rel %d play %d frame %d rev %d/%d anim %d/%d\n",
                     static_cast<int>(g_nav.phase), rd<std::int32_t>(s, 0x14), s[0x10], s[0xf], s[0xd], s[0xc], s[0xa0],
                     rd<std::int32_t>(s, 0x98), s[0xa2], s[0xa3], rd<std::int32_t>(s, 0x20), rd<std::int32_t>(s, 0x24));
    }

    switch (g_nav.phase) {
        case Phase::Idle:
        case Phase::Gap:
            clear_slot0(cursor);
            g_nav.phase = Phase::Press;
            break;
        case Phase::Press:
            write_slot0(cursor, *focus, true, true, false);
            g_nav.phase = Phase::Hold;
            break;
        case Phase::Hold:
            write_slot0(cursor, *focus, false, true, false);
            break;
        case Phase::Release:
            write_slot0(cursor, *focus, false, false, true);
            g_nav.phase = Phase::Gap;  // the screen may change; press the focused button again if it stays
            break;
    }
}

// Host input (src/game_main.cpp): a navigation action (1 up, 2 down, 3 left, 4 right, 5 confirm, 6 next, 7 previous).
// Returns true when the menus have touchable buttons, so the key is used for navigation.
bool valkyrie_pad_nav_action(int action) {
    if (g_buttons.empty()) return false;
    g_nav.active = true;
    g_nav.pending = action;
    return true;
}

// A real touch or mouse click: touch input takes over again.
void valkyrie_pad_nav_touch() {
    if (!g_nav.active) return;
    g_nav = Nav{};
}

// The C name the generated StInfoSSAE::Action (lift/generated/0x3e4924.c) links to.
unsigned long CSprSSBP_StInfoSSAE_isHit(StInfoSSAE *self, int *touch, int *x, int *y) {
    return static_cast<unsigned long>(ssae_is_hit(reinterpret_cast<unsigned char *>(self), touch, x, y));
}

static lift_fn_register lift_reg_ssae_is_hit(0x2e7dccUL, reinterpret_cast<void *>(&ssae_is_hit));
