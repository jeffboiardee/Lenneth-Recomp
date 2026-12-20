// Settings screen (CMenuOptionEnv) additions for desktop play:
//  - a scroll bar on its list (ScrollModule::addScrollBar, as the other scrolling menus call it);
//  - keyboard/controller support, through hooks in lift/pad_nav_port.cpp:
//      * Left/Right on a focused volume bar move it 1%: the bar is touched for a few frames where the new value sits
//        (the game reads it like a finger on the bar, so it updates the bar, ticks and saves as usual). The bar is
//        not touched otherwise, since the game ticks every 8 frames for as long as a finger stays on a bar;
//      * focusing a row below or above the visible part of the list scrolls it into view.
//
// The constructor (ELF 0x33781c, generated/0x43781c.c) and the base destructor (ELF 0x337f54, generated/0x437f54.c)
// are compiled here under other names and wrapped, so the screen is known only while it exists.
//
// CMenuOptionEnv fields used: +0x198 + 8*i StInfoSSAE* (25, from CMenuOptionEnvPosTbl; 8-10 are the BGM / SE / Voice
// bars, touch area +-350 x +-32 around the centre), +0x270 ScrollModule* (centre 631,346, 1198x468), +0x278 / +0x27c /
// +0x280 the three volumes (0-100).
// CMenuOptionEnv::update (ELF 0x3381d8) reads a bar as value = clamp(((u - 0.5) * 1.2 + 0.5) * 100, 0, 100), u being
// the touch position across the touch area (0 left, 1 right).
#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/image_lib_stubs.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace settings_menu_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace settings_menu_generated
#define lift_fn_register settings_menu_generated::no_register
#define CMenuOptionEnv_CMenuOptionEnv CMenuOptionEnv_CMenuOptionEnv_generated
#include "native_port/lift/generated/0x43781c.c"
#undef CMenuOptionEnv_CMenuOptionEnv
#include "native_port/lift/generated/0x437f54.c"
#undef lift_fn_register

namespace {

constexpr float kBarHalfWidth = 350.0f;  // BindTouch(-350, -32, 350, 32)
constexpr float kBarScale = 1.2f;
constexpr int kVolumeStep = 1;
// Cursor updates (two per frame) a bar stays touched after Left/Right.
constexpr int kAdjustTouch = 6;
// CMenuOptionEnv +0x2e0: counts the frames a bar is touched; SoundPlay(2) when it reaches a multiple of 8.
constexpr unsigned long kTickCounter = 0x2e0;
// The list's visible band (ScrollModule centre y 346, height 468), less a margin so a revealed row clears the edge.
constexpr float kListTop = 346.0f - 234.0f;
constexpr float kListBottom = 346.0f + 234.0f;
constexpr float kRevealMargin = 24.0f;
// The descriptions are centred at x 588 (their text part sits 52 px left of the row centre, 640); they are moved to
// start at x 490, clear of the switch (x 345-467).
constexpr float kDescriptionCentre = 588.0f;
constexpr float kDescriptionLeft = 490.0f;
// The Gamepad row (item 11 at y 804): its description, text part 1 ("Reverse Confirm/Cancel Buttons"), starts at
// x 541 and runs behind the Classic button (items 12/13, Simple 436 / Classic 656, 190 wide). It is moved to start
// right of Classic and scaled to end before the scroll bar.
constexpr float kGamepadTextLeft = 541.0f;
constexpr float kGamepadTextNewLeft = 760.0f;
constexpr float kGamepadTextRight = 1172.0f;

unsigned char *g_menu = nullptr;  // the live CMenuOptionEnv, or null
int g_target[3] = {-1, -1, -1};   // value a focused bar is set to, per bar; -1 = not focused yet
int g_touch_left = 0;             // cursor updates the bar stays touched after Left/Right
bool g_reveal_pending = false;    // a focused row waits to be scrolled into view, to this scroll value:
float g_reveal_target = 0;

template <typename T>
void wr(unsigned char *p, unsigned long off, T v) {
    std::memcpy(p + off, &v, sizeof v);
}

template <typename T>
T rd(const unsigned char *p, unsigned long off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

unsigned char *item(int i) { return rd<unsigned char *>(g_menu, 0x198 + 8 * i); }

int bar_index(const void *ssae) {
    if (g_menu == nullptr || ssae == nullptr) return -1;
    for (int i = 0; i < 3; ++i) {
        if (item(8 + i) == ssae) return i;
    }
    return -1;
}

int bar_value(int bar) { return rd<std::int32_t>(g_menu, 0x278 + 4 * bar); }

// Touch x that the game reads back as `value` (aimed at value + 0.5: the conversion truncates).
float bar_x(const unsigned char *bar, int value) {
    const float u = ((value + 0.5f) / 100.0f - 0.5f) / kBarScale + 0.5f;
    return rd<float>(bar, 0x48) - kBarHalfWidth + 2 * kBarHalfWidth * std::fmin(std::fmax(u, 0.0f), 1.0f);
}

void trace_items() {
    if (std::getenv("VALKYRIE_SETTINGS_TRACE") == nullptr) return;
    for (int i = 0; i < 25; ++i) {
        const unsigned char *b = item(i);
        if (b == nullptr) continue;
        std::fprintf(stderr, "settings: item %2d pos (%.0f, %.0f) touch %d drawn %d auto %d count %d\n", i, rd<float>(b, 0x48),
                     rd<float>(b, 0x4c), b[5], b[0xa1], b[0x1c], rd<std::int32_t>(b, 0x94));
    }
}

}  // namespace

// ---- hooks for lift/pad_nav_port.cpp -------------------------------------------------------------------------------

// Where navigation touches a focused button: 0 not a volume bar (its centre); 1 a volume bar, touched at *x (its
// value's position); 2 a volume bar left untouched; 3 as 1, the first frame of the touch (touch-down).
int settings_nav_hold_x(const void *ssae, float *x) {
    const int bar = bar_index(ssae);
    if (bar < 0) return 0;
    if (g_touch_left <= 0) return 2;
    const bool first = g_touch_left == kAdjustTouch;
    --g_touch_left;
    if (g_target[bar] < 0) g_target[bar] = bar_value(bar);
    *x = bar_x(static_cast<const unsigned char *>(ssae), g_target[bar]);
    return first ? 3 : 1;
}

// Left (dir 3) / Right (dir 4) on a focused button: true when it was a volume bar and its value moved.
bool settings_nav_adjust(const void *ssae, int dir) {
    const int bar = bar_index(ssae);
    if (bar < 0 || (dir != 3 && dir != 4)) return false;
    if (g_target[bar] < 0) g_target[bar] = bar_value(bar);
    int v = g_target[bar] + (dir == 4 ? kVolumeStep : -kVolumeStep);
    v = v < 0 ? 0 : v > 100 ? 100 : v;
    if (v == g_target[bar]) return true;  // already at the end: no touch, no tick
    // A fresh press ticks on its first touched frame; held-key repeats keep the game's 8-frame cadence.
    const bool fresh = g_touch_left <= 0;
    if (fresh) wr<std::int32_t>(g_menu, kTickCounter, 7);
    g_target[bar] = v;
    g_touch_left = fresh ? kAdjustTouch : kAdjustTouch - 1;  // a repeat keeps the touch going
    return true;
}

// Every cursor update with the navigation's focus (null when none). A focused volume bar or on/off switch has no
// press animation to show focus, so its opacity pulses (StInfoSSAE +0x6f alpha, as SetAlpha stores it) while focused.
namespace {
unsigned char *g_pulsed = nullptr;  // the bar or switch whose opacity pulses (an item of g_menu), or null
unsigned g_pulse_phase = 0;
}  // namespace

void settings_nav_focus(const void *focus) {
    unsigned char *&pulsed = g_pulsed;
    unsigned &phase = g_pulse_phase;
    unsigned char *now = nullptr;
    if (g_menu != nullptr && focus != nullptr) {
        for (int i : {6, 7, 8, 9, 10}) {
            if (item(i) == focus) now = item(i);
        }
    }
    if (pulsed != nullptr && pulsed != now && g_menu != nullptr) pulsed[0x6f] = 0xff;  // blurred: opaque again
    pulsed = now;
    if (now == nullptr) {
        phase = 0;
        return;
    }
    // Two cursor updates per frame: a 1.2 s cycle, starting opaque.
    constexpr float kPi = 3.14159265f;
    const float wave = 0.5f + 0.5f * std::cos(2 * kPi * static_cast<float>(phase++ % 144) / 144.0f);
    now[0x6f] = static_cast<unsigned char>(255.0f * (0.55f + 0.45f * wave));
}

// Focus moved to a button centred at cy (screen y, down): scrolls the Settings list so it is in view. True when the
// button belongs to the list.
bool settings_nav_reveal(const void *ssae, float cy, float h) {
    if (g_menu == nullptr) return false;
    bool in_list = false;
    for (int i = 0; i < 0x17 && !in_list; ++i) in_list = item(i) == ssae;
    if (!in_list) return false;
    float delta = 0;
    if (cy + h / 2 > kListBottom - kRevealMargin) delta = (cy + h / 2) - (kListBottom - kRevealMargin);
    if (cy - h / 2 < kListTop + kRevealMargin) delta = (cy - h / 2) - (kListTop + kRevealMargin);
    if (delta != 0) {
        auto *scroll = rd<unsigned char *>(g_menu, 0x270);
        // Scroll target, applied by settings_nav_tick once the navigation has let go of the old button.
        const float base = rd<float>(scroll, 0xdc);  // cy is where the row is drawn now
        const float max = rd<float>(scroll, 0xe0);
        float target = base + delta;
        target = target < 0 ? 0 : target > max ? max : target;
        if (std::getenv("VALKYRIE_SETTINGS_TRACE") != nullptr) {
            std::fprintf(stderr, "settings: reveal cy %.0f h %.0f -> scroll %.0f to %.1f (max %.1f)\n", cy, h, delta,
                         target, max);
        }
        g_reveal_target = target;
        g_reveal_pending = true;
    }
    return true;
}

// Once per frame from the navigation, before the menus update; touch_free: the navigation's touch was released on
// the previous frame. ScrollModule::moveFunc ignores a scroll while a touch holds the list (+0xfe), and a held touch
// drags from the value registered at its start (registPos: +0xf0 = +0xdc), so a reveal waits for a free frame.
void settings_nav_tick(bool touch_free) {
    if (g_menu == nullptr) return;
    auto *scroll = rd<unsigned char *>(g_menu, 0x270);
    if (scroll == nullptr) return;
    static int free_frames = 0;
    free_frames = touch_free ? free_frames + 1 : 0;
    if (g_reveal_pending && free_frames >= 2 && scroll[0xfe] == 0) {
        const float now = rd<float>(scroll, 0xdc);
        ScrollModule_moveFunc(reinterpret_cast<ScrollModule *>(scroll), g_reveal_target - now);
        ScrollModule_registPos(reinterpret_cast<ScrollModule *>(scroll));
        g_reveal_pending = false;
    }
    if (std::getenv("VALKYRIE_SETTINGS_TRACE") != nullptr) {
        static float last = -1;
        const float now = rd<float>(scroll, 0xdc);
        if (now != last) std::fprintf(stderr, "settings: scroll now %.1f (hold %d)\n", now, scroll[0xfe]);
        last = now;
        static char last_speed[256] = "";
        char speed[256];
        int n = 0;
        for (int i = 2; i <= 5; ++i) {
            const unsigned char *b = item(i);
            n += std::snprintf(speed + n, sizeof speed - n, " [%d: %.1f/%d play %d a3 %d h%d L%d]", i, rd<float>(b, 0x98),
                               rd<std::int32_t>(b, 0x94), b[0xa0], b[0xa3], b[0x10], b[0x29]);
        }
        if (std::strcmp(speed, last_speed) != 0) std::fprintf(stderr, "settings: speed%s\n", speed);
        std::memcpy(last_speed, speed, sizeof speed);
        static int last_tick = -1;
        const int tick = rd<std::int32_t>(g_menu, kTickCounter);
        if (tick != last_tick) std::fprintf(stderr, "settings: bar tick counter %d%s\n", tick, (tick & 7) == 0 ? " (click)" : "");
        last_tick = tick;
    }
}

// ---- wrapped constructor / destructor ------------------------------------------------------------------------------

void CMenuOptionEnv_CMenuOptionEnv(CMenuOptionEnv *self) {
    CMenuOptionEnv_CMenuOptionEnv_generated(self);
    g_menu = reinterpret_cast<unsigned char *>(self);
    g_target[0] = g_target[1] = g_target[2] = -1;
    g_touch_left = 0;
    g_pulsed = nullptr;
    g_reveal_pending = false;
    if (std::getenv("VALKYRIE_SETTINGS_NOBAR") == nullptr) {
        if (auto *scroll = rd<ScrollModule *>(g_menu, 0x270)) ScrollModule_addScrollBar(scroll, 0x271a, 0.0f);
    }
    // The Face display / Auto-battle descriptions are text part 0 of rows 19 / 20 (FLabel* at StInfoSSAE +0x8d8; the
    // constructor sets them from ConfigEnvTbl). Left-aligned right of the on/off switch instead of centred over it.
    for (int i = 19; i <= 20; ++i) {
        unsigned char *row = item(i);
        auto *label = row != nullptr ? rd<FLabel *>(row, 0x8d8) : nullptr;
        if (label == nullptr) continue;
        if (std::getenv("VALKYRIE_SETTINGS_TRACE") != nullptr)
            std::fprintf(stderr, "settings: description %d at (%.1f, %.1f) width %.1f\n", i,
                         rd<float>(reinterpret_cast<unsigned char *>(label), 0x58),
                         rd<float>(reinterpret_cast<unsigned char *>(label), 0x5c), FLabel_calcStringWidth(label));
        const float left = kDescriptionCentre - FLabel_calcStringWidth(label) / 2;
        FLabel_addPosition(label, kDescriptionLeft - left, 0.0f);
    }
    if (unsigned char *row = item(11)) {
        if (auto *label = rd<FLabel *>(row, 0x8d8 + 0x50 * 1)) {
            const float width = FLabel_calcStringWidth(label);
            const float room = kGamepadTextRight - kGamepadTextNewLeft;
            if (width > room) FLabel_setScale(label, room / width, room / width, false);
            FLabel_addPosition(label, kGamepadTextNewLeft - kGamepadTextLeft, 0.0f);
        }
    }
    trace_items();
    if (std::getenv("VALKYRIE_SETTINGS_TRACE") != nullptr) {
        for (int i : {11, 12, 13}) {
            unsigned char *row = item(i);
            for (int part = 0; row != nullptr && part < 10; ++part) {
                auto *label = rd<FLabel *>(row, 0x8d8 + 0x50 * part);
                if (label == nullptr) continue;
                const auto *l = reinterpret_cast<unsigned char *>(label);
                std::fprintf(stderr, "settings: item %d part %d label at (%.1f, %.1f) width %.1f\n", i, part,
                             rd<float>(l, 0x58), rd<float>(l, 0x5c), FLabel_calcStringWidth(label));
            }
        }
    }
}

namespace {

lift_x01 settings_menu_dtor(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                            uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                            double d7) {
    if (reinterpret_cast<unsigned char *>(a0) == g_menu) {
        g_menu = nullptr;
        g_pulsed = nullptr;
    }
    return asm_337f54(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}

}  // namespace

static lift_fn_register lift_reg_settings_menu_ctor(0x33781cUL, reinterpret_cast<void *>(&CMenuOptionEnv_CMenuOptionEnv));
static lift_fn_register lift_reg_settings_menu_dtor(0x337f54UL, reinterpret_cast<void *>(&settings_menu_dtor));
