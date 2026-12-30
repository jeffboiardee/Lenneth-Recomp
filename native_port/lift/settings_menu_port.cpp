// Settings screen (CMenuOptionEnv) additions for desktop play:
//  - a scroll bar on its list (ScrollModule::addScrollBar, as the other scrolling menus call it);
//  - keyboard/controller support, through hooks in lift/pad_nav_port.cpp:
//      * Left/Right on a focused volume bar move it 1%: the bar is touched for a few frames where the new value sits
//        (the game reads it like a finger on the bar, so it updates the bar, ticks and saves as usual). The bar is
//        not touched otherwise, since the game ticks every 8 frames for as long as a finger stays on a bar;
//      * focusing a row below or above the visible part of the list scrolls it into view;
//  - a Tap to run row (options.tap_to_run) between Voice vol. and Auto-battle (see "Tap to run row" below);
//  - a Rumble Intensity row (input.rumble_intensity) at the end, a bar like Voice vol.'s in steps of 25% (see "Rumble
//    Intensity row" below);
//  - no Face display row: it is Show Portraits in Options > Display & Voices (camp_settings_menu_port.cpp). Its board
//    and switch (ids 19 / 6) are still bound, for the game's code, but hidden and untouchable, under Auto-battle.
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
#include "native_port/src/vp_settings.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace settings_menu_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace settings_menu_generated
// The constructor binds its rows through settings_autobind, which moves the rows below the volumes down one row and
// binds the Tap to run row in the gap.
static void settings_autobind(CSprSSBP *ssbp, StSSAETbl *tbl, StInfoSSAE **out, int count, void *scroll,
                              StAutoBindOption *option);
#define lift_fn_register settings_menu_generated::no_register
#define CMenuOptionEnv_CMenuOptionEnv CMenuOptionEnv_CMenuOptionEnv_generated
#define CSprSSBP_AutoBindAnimationFromTbl settings_autobind
#include "native_port/lift/generated/0x43781c.c"
#undef CSprSSBP_AutoBindAnimationFromTbl
#undef CMenuOptionEnv_CMenuOptionEnv
#include "native_port/lift/generated/0x437f54.c"
#undef lift_fn_register

namespace {

constexpr float kBarHalfWidth = 350.0f;  // BindTouch(-350, -32, 350, 32)
constexpr float kBarScale = 1.2f;
constexpr int kVolumeStep = 1;
// Cursor updates (two per frame) a bar stays touched after Left/Right.
constexpr int kAdjustTouch = 6;
// CMenuOptionEnv +0x2e0: counts the frames a bar is touched; SoundPlay(2) when it reaches a multiple of 8 (kept from
// it by lift/settings_update_port.cpp). Traced only.
constexpr unsigned long kTickCounter = 0x2e0;
// The list's visible band (ScrollModule centre y 346, height 468), less a margin so a revealed row clears the edge.
constexpr float kListTop = 346.0f - 234.0f;
constexpr float kListBottom = 346.0f + 234.0f;
constexpr float kRevealMargin = 24.0f;

unsigned char *g_menu = nullptr;  // the live CMenuOptionEnv, or null
unsigned char *g_tap_board = nullptr;   // the Tap to run row's board and switch (see below), or null
unsigned char *g_tap_switch = nullptr;
unsigned char *g_rumble_board = nullptr;  // the Rumble Intensity row's board and bar, or null
unsigned char *g_rumble_bar = nullptr;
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

// A row of the list: one of the constructor's or an added row's.
bool in_list(const void *ssae) {
    if (ssae == nullptr) return false;
    if (ssae == g_tap_board || ssae == g_tap_switch || ssae == g_rumble_board || ssae == g_rumble_bar) return true;
    for (int i = 0; i < 0x17; ++i) {
        if (item(i) == ssae) return true;
    }
    return false;
}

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

bool valkyrie_slider_is(const void *ssae);  // lift/camp_settings_menu_port.cpp
bool valkyrie_slider_adjust(const void *ssae, int dir);

// ---- hooks for lift/pad_nav_port.cpp -------------------------------------------------------------------------------

// Where navigation touches a focused button: 0 not a volume bar (its centre); 1 a volume bar, touched at *x (its
// value's position); 2 a volume bar left untouched; 3 as 1, the first frame of the touch (touch-down).
int settings_nav_hold_x(const void *ssae, float *x) {
    if (valkyrie_slider_is(ssae)) return 2;
    if (ssae != nullptr && ssae == g_rumble_bar) return 2;  // settings_nav_adjust sets it without a touch
    const int bar = bar_index(ssae);
    if (bar < 0) return 0;
    if (g_touch_left <= 0) return 2;
    const bool first = g_touch_left == kAdjustTouch;
    --g_touch_left;
    if (g_target[bar] < 0) g_target[bar] = bar_value(bar);
    *x = bar_x(static_cast<const unsigned char *>(ssae), g_target[bar]);
    return first ? 3 : 1;
}

static bool rumble_adjust(int dir);

// Left (dir 3) / Right (dir 4) on a focused button: true when it was a volume bar and its value moved.
bool settings_nav_adjust(const void *ssae, int dir) {
    if (valkyrie_slider_is(ssae)) return valkyrie_slider_adjust(ssae, dir);
    if (ssae != nullptr && ssae == g_rumble_bar) return rumble_adjust(dir);
    const int bar = bar_index(ssae);
    if (bar < 0 || (dir != 3 && dir != 4)) return false;
    if (g_target[bar] < 0) g_target[bar] = bar_value(bar);
    int v = g_target[bar] + (dir == 4 ? kVolumeStep : -kVolumeStep);
    v = v < 0 ? 0 : v > 100 ? 100 : v;
    if (v == g_target[bar]) return true;  // already at the end: no touch
    // No click: lift/settings_update_port.cpp keeps the game's bar tick counter from reaching its sound.
    const bool fresh = g_touch_left <= 0;
    g_target[bar] = v;
    g_touch_left = fresh ? kAdjustTouch : kAdjustTouch - 1;  // a repeat keeps the touch going
    return true;
}

bool valkyrie_tap_to_run();

// Left (dir 3) / Right (dir 4) on a focused on/off switch (item 6 face display, +0x288; item 7 auto, +0x28c; non-zero
// = on, the knob played forward): 1 when it must be pressed to reach off (Left) / on (Right), 2 when it already is,
// 0 not a switch.
int settings_nav_switch(const void *ssae, int dir) {
    if (g_menu == nullptr || ssae == nullptr || (dir != 3 && dir != 4)) return 0;
    for (int i : {6, 7}) {
        if (item(i) != ssae) continue;
        const bool on = rd<std::int32_t>(g_menu, i == 6 ? 0x288 : 0x28c) != 0;
        return on == (dir == 4) ? 2 : 1;
    }
    if (ssae == g_tap_switch) return valkyrie_tap_to_run() == (dir == 4) ? 2 : 1;
    return 0;
}

// Every cursor update with the navigation's focus (null when the keyboard/controller is not in use). A volume bar or
// on/off switch has no press animation to show focus, so while navigating the focused one fades to full opacity and
// the others to half (StInfoSSAE +0x6f alpha, as SetAlpha stores it); all are opaque again when navigation stops.
namespace {
float g_fade[7] = {1, 1, 1, 1, 1, 1, 1};  // opacity of items 6-10, the Tap to run switch and the Rumble bar
constexpr float kFadeStep = 0.04f;  // per cursor update (two per frame): about 0.2 s from half to full
}  // namespace

void settings_nav_focus(const void *focus) {
    if (g_menu == nullptr) return;
    if (focus == nullptr) {  // not navigating: left to the game once all are opaque again
        bool faded = false;
        for (float a : g_fade) faded = faded || a < 1;
        if (!faded) return;
    }
    for (int i = 6; i <= 12; ++i) {
        unsigned char *b = i == 12 ? g_rumble_bar : i == 11 ? g_tap_switch : item(i);
        if (b == nullptr || i == 6) continue;  // 6: Face display, hidden
        const float target = focus == nullptr || b == focus ? 1.0f : 0.5f;
        float &a = g_fade[i - 6];
        a = a < target ? std::fmin(a + kFadeStep, target) : std::fmax(a - kFadeStep, target);
        b[0x6f] = static_cast<unsigned char>(255.0f * a + 0.5f);
    }
}

// The Settings list's ScrollModule when ssae is one of its rows, else null (lift/scroll_nav_port.cpp).
const void *settings_nav_list_of(const void *ssae) {
    if (g_menu == nullptr || !in_list(ssae)) return nullptr;
    return rd<unsigned char *>(g_menu, 0x270);
}

// Focus moved to a button centred at cy (screen y, down): scrolls the Settings list so it is in view. True when the
// button belongs to the list.
bool settings_nav_reveal(const void *ssae, float cy, float h) {
    if (g_menu == nullptr) return false;
    if (!in_list(ssae)) return false;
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

// ---- Tap to run row ------------------------------------------------------------------------------------------------
// A row added between Voice vol. and Auto-battle: an on/off switch for options.tap_to_run (vp-settings.ini; false by
// default). On: the D-pad / arrow keys walk, and a direction pressed twice (or held 3 s) runs (src/game_main.cpp).
// Off: a direction press runs at once. Auto-battle (board and switch) is bound one row lower, where the hidden Face
// display row was (it stays at its old place, under Auto-battle); Gamepad keeps its place, so the list's length does
// not change.
// The row is a copy of the Auto-battle board (title part hidden, a font label in its place) and switch.

int valkyrie_label_button_ex(void *btn, const char *anchor, const char *hide, const char *text, int size, unsigned colour,
                             bool edge, unsigned shadow, int align, int dx, int dy, bool drop_shadow);  // camp_settings_menu_port.cpp
void valkyrie_hide_part(void *btn, const char *part);
int valkyrie_rumble_intensity();                     // rumble_port.cpp
void valkyrie_set_rumble_intensity(int percent);

namespace {
constexpr int kEntrySize = 0x128;  // StSSAETbl: +0 id, +0x14 y
constexpr int kRowStep = 109;
constexpr int kTapRunBoardId = 20;  // Auto-battle board (camp_op_cnfg, anim 05), y 586
constexpr int kTapRunSwitchId = 7;  // Auto-battle switch (camp_btn_onoff), x 406, y 586
constexpr const char *kTapRunKey = "options.tap_to_run";
constexpr const char *kTapRunTitle = "Tap to run";
constexpr const char *kTapRunText = "Double-tap a direction to run.";

constexpr int kRumbleBoardId = 18;  // Voice vol. board, y 477
constexpr int kRumbleBarId = 10;    // Voice vol. bar (camp_op_cnfg_gauge03), x 678, y 477
constexpr int kRumbleY = 804 + kRowStep;  // under Gamepad, the last row
constexpr int kRumbleStep = 25;

StInfoSSAE *g_new_out[0x19] = {};  // the added rows' bindings, by table id
bool g_tap_bound = false;

bool tap_lower(int id) {
    switch (id) {
    case 20: case 7: return true;
    default: return false;
    }
}

void tap_switch_anime(bool on) {
    if (g_tap_switch == nullptr) return;
    auto *sw = reinterpret_cast<StInfoSSAE *>(g_tap_switch);
    if (on) CSprSSBP_StInfoSSAE_Play(sw, false);
    else CSprSSBP_StInfoSSAE_PlayReverse(sw, 0, false);
    CSprSSBP_StInfoSSAE_SetFrame(sw, 10);
}

CSprSSBP *menu_ssbp() {
    auto *mgr = *reinterpret_cast<CSSBPManager **>(*reinterpret_cast<void **>(&LIFT_DATA_AT(0xac35b8UL)));
    return mgr != nullptr ? reinterpret_cast<CSprSSBP *>(CSSBPManager_GetSSBP(mgr, 0)) : nullptr;
}
}  // namespace

static bool g_tap_to_run = false;
static bool g_tap_to_run_read = false;

bool valkyrie_tap_to_run() {
    if (!g_tap_to_run_read) {
        g_tap_to_run_read = true;
        bool v = false;
        if (vp_settings_bool(kTapRunKey, &v)) g_tap_to_run = v;
    }
    return g_tap_to_run;
}

void valkyrie_set_tap_to_run(bool on) {
    g_tap_to_run_read = true;
    if (g_tap_to_run == on) return;
    g_tap_to_run = on;
    vp_settings_set_bool(kTapRunKey, on);
}

static void settings_autobind(CSprSSBP *ssbp, StSSAETbl *tbl, StInfoSSAE **out, int count, void *scroll,
                              StAutoBindOption *option) {
    // AutoBind stops at the entry with id -1. The tables stay alive: bound animations may point into them.
    static unsigned char moved[0x19 * kEntrySize];
    static unsigned char added[5 * kEntrySize];
    const auto *src = reinterpret_cast<const unsigned char *>(tbl);
    int n = 0;
    while (n < 0x18 && rd<std::int32_t>(src, n * kEntrySize) != -1) ++n;
    std::memcpy(moved, src, (n + 1) * kEntrySize);
    int a = 0;
    for (int i = 0; i < n; ++i) {
        unsigned char *e = moved + i * kEntrySize;
        const int id = rd<std::int32_t>(e, 0);
        if (id == kTapRunBoardId || id == kTapRunSwitchId || id == kRumbleBoardId || id == kRumbleBarId) {
            if (a < 4) std::memcpy(added + kEntrySize * a, e, kEntrySize);
            if (a < 4 && (id == kRumbleBoardId || id == kRumbleBarId)) wr<std::int32_t>(added, kEntrySize * a + 0x14, kRumbleY);
            ++a;
        }
        if (tap_lower(id)) wr<std::int32_t>(e, 0x14, rd<std::int32_t>(e, 0x14) + kRowStep);
    }
    CSprSSBP_AutoBindAnimationFromTbl(ssbp, reinterpret_cast<StSSAETbl *>(moved), out, count, scroll, option);
    g_tap_bound = false;
    if (a != 4 || std::getenv("VALKYRIE_SETTINGS_NOTAPRUN") != nullptr) return;
    std::memcpy(added + kEntrySize * 4, moved + n * kEntrySize, kEntrySize);  // terminator
    std::memset(g_new_out, 0, sizeof g_new_out);
    CSprSSBP_AutoBindAnimationFromTbl(ssbp, reinterpret_cast<StSSAETbl *>(added), g_new_out, 0x19, scroll, option);
    g_tap_bound = true;
}

namespace {
// After the constructor: the added row's setup, as the constructor does the Auto-battle board and switch.
void tap_row_setup(CMenuOptionEnv *self) {
    g_tap_board = g_tap_switch = nullptr;
    if (!g_tap_bound) return;
    g_tap_bound = false;
    auto *board = g_new_out[kTapRunBoardId];
    auto *sw = g_new_out[kTapRunSwitchId];
    if (board == nullptr || sw == nullptr) return;
    auto *scroll = rd<ScrollModule *>(g_menu, 0x270);
    const int group = rd<std::int32_t>(g_menu, 0x60);
    CSprSSBP_StInfoSSAE_SetGroup(board, group);
    FLabel_addPosition(rd<FLabel *>(reinterpret_cast<unsigned char *>(board), 0x9c8), 10.0f, 1.0f);
    ScrollModule_addButton(scroll, board);
    CSprSSBP_StInfoSSAE_SetGroup(sw, group);
    ScrollModule_addButton(scroll, sw);
    CSprSSBP_StInfoSSAE_ChangeAnime(sw, 1, false);
    CSprSSBP_StInfoSSAE_SetFrame(sw, 10);
    wr<std::uint16_t>(reinterpret_cast<unsigned char *>(sw), 5, 0x101);
    CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(board), nullptr, "%s", kTapRunText);
    g_tap_board = reinterpret_cast<unsigned char *>(board);
    g_tap_switch = reinterpret_cast<unsigned char *>(sw);
    if (std::getenv("VALKYRIE_SETTINGS_TRACE") != nullptr) {
        const int parts = rd<std::int32_t>(g_tap_board, 0x4c8);
        std::fprintf(stderr, "settings: tap row board parts:");
        for (int k = 0; k < parts && k < 64; ++k) {
            const char *name = rd<const char *>(g_tap_board, 0x4d0 + 8 * k);
            std::fprintf(stderr, " %s", name != nullptr ? name : "-");
        }
        std::fprintf(stderr, "\n");
    }
    // The title: the board's own (camp_txt_config_speed, "Auto-battle") hidden, a label in its style in its place.
    valkyrie_label_button_ex(g_tap_board, "root", "camp_txt_config_speed", kTapRunTitle, 36, 0xff1c1c26u, false,
                             0xff60e0f0u, 0, -552, -5, true);
    tap_switch_anime(valkyrie_tap_to_run());
    (void)self;
}

// ---- Rumble Intensity row --------------------------------------------------------------------------------------------
// A copy of the Voice vol. row (board and bar) under Gamepad, for input.rumble_intensity (lift/rumble_port.cpp): 0 (off) to
// 100 in steps of 25. ScrollModule::addButton makes the list one row longer.

void rumble_show() {
    if (g_rumble_bar == nullptr) return;
    const int v = valkyrie_rumble_intensity();
    CSprSSBP_StInfoSSAE_SetFrame(reinterpret_cast<StInfoSSAE *>(g_rumble_bar), 100 - v);
    // As CMenuOptionEnv::updateAnime shows a volume: the board's text part 3, before its "%".
    CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(g_rumble_board), reinterpret_cast<const char *>(3), "%d", v);
}

void rumble_row_setup() {
    g_rumble_board = g_rumble_bar = nullptr;
    auto *board = g_new_out[kRumbleBoardId];
    auto *bar = g_new_out[kRumbleBarId];
    if (board == nullptr || bar == nullptr) return;
    auto *scroll = rd<ScrollModule *>(g_menu, 0x270);
    const int group = rd<std::int32_t>(g_menu, 0x60);
    CSprSSBP_StInfoSSAE_SetGroup(board, group);
    if (auto *label = rd<FLabel *>(reinterpret_cast<unsigned char *>(board), 0x9c8)) FLabel_addPosition(label, 10.0f, 1.0f);
    ScrollModule_addButton(scroll, board);
    CSprSSBP_StInfoSSAE_SetGroup(bar, group);
    ScrollModule_addButton(scroll, bar);
    CSprSSBP_StInfoSSAE_BindTouch(bar, -0x15e, -0x20, 0x15e, 0x20);
    wr<std::uint16_t>(reinterpret_cast<unsigned char *>(bar), 5, 0x101);
    g_rumble_board = reinterpret_cast<unsigned char *>(board);
    g_rumble_bar = reinterpret_cast<unsigned char *>(bar);
    if (std::getenv("VALKYRIE_SETTINGS_TRACE") != nullptr) {
        const int parts = rd<std::int32_t>(g_rumble_board, 0x4c8);
        std::fprintf(stderr, "settings: rumble row board parts:");
        for (int k = 0; k < parts && k < 64; ++k) {
            const char *name = rd<const char *>(g_rumble_board, 0x4d0 + 8 * k);
            std::fprintf(stderr, " %s", name != nullptr ? name : "-");
        }
        std::fprintf(stderr, "\n");
    }
    valkyrie_label_button_ex(g_rumble_board, "root", "camp_txt_config_speed", "Rumble Intensity", 30, 0xff1c1c26u, false, 0xff60e0f0u, 0,
                             -552, -5, true);
    rumble_show();
}

// The bar under a finger or the mouse, read as the game reads the volume bars, to the nearest step.
void rumble_touch() {
    if (g_rumble_bar == nullptr) return;
    float at[4] = {};
    if (!(CSprSSBP_StInfoSSAE_IsTouch(g_rumble_bar, at) & 1)) return;
    if (!CSprSSBP_StInfoSSAE_IsTriggered(reinterpret_cast<StInfoSSAE *>(g_rumble_bar))) return;
    const float v = ((at[0] - 0.5f) * kBarScale + 0.5f) * 100.0f;
    const int step = static_cast<int>(std::lround(std::fmin(std::fmax(v, 0.0f), 100.0f) / kRumbleStep)) * kRumbleStep;
    if (step == valkyrie_rumble_intensity()) return;
    valkyrie_set_rumble_intensity(step);
    rumble_show();
}

// The Face display row (board id 19, switch id 6): hidden and untouchable.
void face_row_hide() {
    for (int id : {19, 6}) {
        unsigned char *b = item(id);
        if (b == nullptr) continue;
        CSprSSBP_StInfoSSAE_SetDisp(reinterpret_cast<long>(b), 0);
        b[5] = 0;
    }
}

void tap_row_destroy() {
    if (g_tap_board == nullptr && g_tap_switch == nullptr) return;
    if (CSprSSBP *ssbp = menu_ssbp()) {
        if (g_tap_switch != nullptr) CSprSSBP_DestroySSAE(ssbp, reinterpret_cast<StInfoSSAE *>(g_tap_switch));
        if (g_tap_board != nullptr) CSprSSBP_DestroySSAE(ssbp, reinterpret_cast<StInfoSSAE *>(g_tap_board));
    }
    g_tap_board = g_tap_switch = nullptr;
}

void rumble_row_destroy() {
    if (g_rumble_board == nullptr) return;
    if (CSprSSBP *ssbp = menu_ssbp()) {
        CSprSSBP_DestroySSAE(ssbp, reinterpret_cast<StInfoSSAE *>(g_rumble_bar));
        CSprSSBP_DestroySSAE(ssbp, reinterpret_cast<StInfoSSAE *>(g_rumble_board));
    }
    g_rumble_board = g_rumble_bar = nullptr;
}
}  // namespace

// One step down (dir 3) or up (4) from the keyboard or controller. Held, it repeats slower than the 1% volume steps.
static bool rumble_adjust(int dir) {
    if (dir != 3 && dir != 4) return false;
    using Clock = std::chrono::steady_clock;
    static Clock::time_point last{};
    const auto now = Clock::now();
    if (now - last < std::chrono::milliseconds(100)) return true;
    const int old = valkyrie_rumble_intensity();
    // A value between two steps (from vp-settings.ini) goes to the next one that way.
    const int v = dir == 4 ? (old / kRumbleStep + 1) * kRumbleStep : (old + kRumbleStep - 1) / kRumbleStep * kRumbleStep - kRumbleStep;
    const int to = v < 0 ? 0 : v > 100 ? 100 : v;
    if (to == old) return true;
    last = now;
    valkyrie_set_rumble_intensity(to);
    rumble_show();
    return true;
}

// From CMenuOptionEnv::update (lift/settings_update_port.cpp), after it: the Tap to run switch, as update handles the
// Auto-battle one (released: click, flip, animate).
void settings_menu_extra_update(void *menu) {
    if (menu != g_menu) return;
    rumble_touch();
    if (g_tap_switch == nullptr) return;
    if (CSprSSBP_StInfoSSAE_IsRelease(g_tap_switch) & 1) {
        lift_fcall(0x327878UL, 2);  // CMenuManager::SoundPlay
        valkyrie_set_tap_to_run(!valkyrie_tap_to_run());
        tap_switch_anime(valkyrie_tap_to_run());
    }
}

// CVPDataBase::s_pInstance, or null.
unsigned char *settings_db() {
    auto **slot = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(0xac0c98UL));
    return slot != nullptr ? *slot : nullptr;
}

// CMenuOptionEnv::setDefault (Default button), after it: Tap to run goes back on too. Face display (CVPDataBase +0x14
// and the screen's copy at +0x288, hidden here) keeps the value it had before (face: -1 = unknown), the one Show
// Portraits gave it.
void settings_menu_extra_default(void *menu, int face) {
    if (menu != g_menu) return;
    if (unsigned char *db = settings_db(); db != nullptr && face >= 0) {
        wr<std::int32_t>(db, 0x14, face);
        wr<std::int32_t>(g_menu, 0x288, face);
    }
    if (g_rumble_bar != nullptr && valkyrie_rumble_intensity() != 100) {
        valkyrie_set_rumble_intensity(100);
        rumble_show();
    }
    if (g_tap_switch == nullptr) return;
    if (valkyrie_tap_to_run()) {  // the default is off
        valkyrie_set_tap_to_run(false);
        tap_switch_anime(false);
    }
}

static void settings_menu_install();

// ---- wrapped constructor / destructor ------------------------------------------------------------------------------

void CMenuOptionEnv_CMenuOptionEnv(CMenuOptionEnv *self) {
    settings_menu_install();
    CMenuOptionEnv_CMenuOptionEnv_generated(self);
    g_menu = reinterpret_cast<unsigned char *>(self);
    g_target[0] = g_target[1] = g_target[2] = -1;
    g_touch_left = 0;
    for (float &a : g_fade) a = 1;
    g_reveal_pending = false;
    const bool added = g_tap_bound;
    tap_row_setup(self);
    if (added) rumble_row_setup();
    face_row_hide();
    if (std::getenv("VALKYRIE_SETTINGS_NOBAR") == nullptr) {
        if (auto *scroll = rd<ScrollModule *>(g_menu, 0x270)) ScrollModule_addScrollBar(scroll, 0x271a, 0.0f);
    }
    // The Gamepad row's description (item 11, text part 1, left-aligned at x 762) runs into the scroll bar: scaled to
    // end at x 1195.
    if (unsigned char *row = item(11)) {
        if (auto *label = rd<FLabel *>(row, 0x8d8 + 0x50 * 1)) {
            constexpr float kRoom = 1195.0f - 762.0f;
            const float width = FLabel_calcStringWidth(label);
            if (width > kRoom) FLabel_setScale(label, kRoom / width, kRoom / width, false);
        }
    }
    trace_items();
    if (std::getenv("VALKYRIE_SETTINGS_TRACE") != nullptr) {
        for (int i : {7, 11, 12, 13, 19, 20}) {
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
        tap_row_destroy();
        rumble_row_destroy();
        g_menu = nullptr;
    }
    return asm_337f54(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}

}  // namespace

namespace {
void *g_orig_set_default = nullptr;

lift_x01 settings_menu_set_default(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                                   uint64_t a6, uint64_t a7, double d0, double d1, double d2, double d3, double d4,
                                   double d5, double d6, double d7) {
    using Fn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                            double, double, double, double, double, double, double);
    const unsigned char *db = settings_db();
    const int face = db != nullptr ? rd<std::int32_t>(db, 0x14) : -1;
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    const lift_x01 r = reinterpret_cast<Fn>(g_orig_set_default)(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5,
                                                                 d6, d7);
    settings_menu_extra_default(reinterpret_cast<void *>(a0), face);
    return r;
}
}  // namespace

// CMenuOptionEnv::setDefault (ELF 0x337d60) is wrapped at the first Settings screen, once every function is registered.
static void settings_menu_install() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    auto &table = lift_fn_table();
    auto it = table.find(0x337d60UL);
    if (it == table.end()) return;
    g_orig_set_default = it->second;
    it->second = reinterpret_cast<void *>(&settings_menu_set_default);
}

static lift_fn_register lift_reg_settings_menu_ctor(0x33781cUL, reinterpret_cast<void *>(&CMenuOptionEnv_CMenuOptionEnv));
static lift_fn_register lift_reg_settings_menu_dtor(0x337f54UL, reinterpret_cast<void *>(&settings_menu_dtor));
