#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <unordered_map>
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

// Screen-specific behaviour (lift/settings_menu_port.cpp): volume bars and scrolling lists.
int settings_nav_hold_x(const void *ssae, float *x);
bool settings_nav_adjust(const void *ssae, int dir);
bool settings_nav_reveal(const void *ssae, float cy, float h);
bool valkyrie_settings_pages_reveal(const void *ssae);  // lift/camp_settings_menu_port.cpp
void common_dialog_nav_install();                         // lift/common_dialog_nav_port.cpp
bool common_dialog_nav_button(const void *ssae, bool *no);
bool scroll_nav_reveal(const void *ssae, float cy, float h);
bool scroll_nav_loop_step(const void *ssae, int dir, float h);
bool scroll_nav_first_visible_pending(const void *focus, float *top, float *bottom, float *left, float *right);
bool scroll_nav_same_list(const void *a, const void *b);
void settings_nav_tick(bool touch_free);
void settings_nav_focus(const void *focus);
bool movie_gallery_nav_is_tile(const void *ssae);
const void *movie_gallery_nav_default();
void movie_gallery_nav_default_taken();
int settings_nav_switch(const void *ssae, int dir);
bool sound_mode_nav_arrow(const void *ssae, int dir);
const void *sound_mode_nav_default();
bool camp_settings_nav_is_next_page(const void *ssae);  // lift/camp_settings_menu_port.cpp
void sound_mode_nav_default_taken();
bool valkyrie_movie_playing();  // lift/xp_movie_port.cpp
bool save_pages_nav_is_arrow(const void *ssae);  // lift/save_pages_port.cpp
bool save_pages_nav_edge(const void *ssae, int dir);
const void *save_pages_nav_default();
const void *save_pages_nav_confirm_target(const void *ssae);
void save_pages_nav_default_taken();

namespace {

constexpr unsigned long kGetMultiTouchPosition = 0x2e80e8UL;
constexpr unsigned long kMenuSoundPlay = 0x327878UL;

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

// Cursor updates (two per rendered frame at 60 fps) between a focus change and the new button's press, so the old
// button's release animation plays first and quick moves across a row do not ripple.
constexpr int kFocusDelay = 3;
// The press animation is held at this share of its length while the button is focused: the shrink is (nearly) done
// and the highlight has just passed its peak (light background, darker text). Blurring lets the game play the rest.
constexpr float kHoldShare = 0.56f;

struct Nav {
    bool active = false;
    const void *focus = nullptr;
    const void *came_from = nullptr;  // the button focused before, for stepping straight back
    int came_dir = 0;                 // the direction (1-4) that left came_from, 0 after Tab or the first focus
    Phase phase = Phase::Idle;
    int delay = 0;    // cursor updates left in Gap before the press
    bool chime = false;  // play the select sound when the press starts (a focus move, not a re-press after confirm)
    bool parked = false;   // confirmed: focus kept for navigation, the button left unpressed (not highlighted)
    bool confirm_after_press = false;  // a confirm (or Left/Right acting as one) waiting for its press to start
    int side_hold = 0;  // Left (3) / Right (4) held on a Sound Mode track arrow: the arrow stays touched until key up
    int pending = 0;  // queued action: 1 up, 2 down, 3 left, 4 right, 5 confirm, 6 next, 7 previous
} g_nav;
// When the game last asked IsTouch / IsRelease / IsTrigger about a button (cursor update count). Only the active
// menu asks; a menu left underneath another (Collection under Sound Mode) still has its buttons hit-tested.
std::unordered_map<const void *, unsigned> g_queried;
unsigned g_tick = 0;
std::unordered_map<const void *, unsigned> g_first_seen;  // cursor update each button was first listed
constexpr unsigned kQueryWindow = 120;  // cursor updates (1 s)
bool g_touch_ok = false;  // the focused button's touch counts for IsTouch this update (see pad_nav_touch_counts)
// In battles the screen keeps its hidden buttons touchable but parked outside the 1280x720 view (attack buttons
// below it, the target arrows and a banner above or beside it); there only on-screen buttons are navigated.
bool g_onscreen_only = false;
// A game controller is connected (set by the host every frame). Its buttons stand in for a menu's Back button (B) and
// floating page arrows (L1 / R1), so those are not focused, and Back is not shown.
bool g_controller = false;
// A key press, click or touch (not a controller button) shows the menus' Back button and page arrows again while a
// controller is connected; the next controller button, or the menu closing (no Back on screen), hides them again.
bool g_show_back = false;
// Back and the page arrows are left to the controller's buttons (hidden and not focused).
bool back_by_controller() { return g_controller && !g_show_back; }
// Buttons focused on screens that were left (a confirm opened another screen): when one shows again (Back), it is
// focused again, highlighted, as it was. Most recent last.
std::vector<const void *> g_focus_stack;
// The host allows focusing a new screen's first choice by itself: menu navigation applies and the last input was a key
// or controller (not a touch / click). See valkyrie_pad_nav_set_auto_focus.
bool g_auto_focus = false;
const void *g_long_tap_req = nullptr;  // a long tap asked for on this button (valkyrie_pad_nav_long_tap)
int g_settled = 0;
unsigned g_set_changed_tick = 0;  // cursor update the button set last changed (trace)
constexpr int kAutoFocusUpdates = 12;  // 6 frames
// Up / Down scrolled a recycled-row list a row (scroll_nav_loop_step): the move, tried again after this many updates.
int g_loop_retry = 0;
int g_loop_retry_wait = 0;
constexpr std::size_t kFocusStackMax = 8;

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
    if (g_onscreen_only && (b.cx < 0 || b.cx > 1280 || b.cy < 0 || b.cy > 720)) return;
    // In battles a fully transparent button (alpha +0x6f) is hidden on purpose (the Simple / Classic switch with a
    // controller, game_main.cpp update_battle_controller_ui): not navigated either.
    if (g_onscreen_only && static_cast<const unsigned char *>(self)[0x6f] == 0) return;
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

// The Back button every menu puts in the top-right corner (CMenuBase::getBackButtonXPos, y 40).
bool is_back_button(const Button &b) { return b.cy < 90.0f && b.cx > 1100.0f; }
// A floating previous / next page arrow at the left or right edge, about halfway down (valkyrie_pad_nav_side_arrow).
bool is_page_arrow(const Button &b) { return (b.cx < 128.0f || b.cx > 1152.0f) && std::fabs(b.cy - 360.0f) < 120.0f; }
// A battle menu's return arrow at the right edge, near the top (the item list's at (1256, 254) 60x80, "Who will
// use?"'s at (1240, 128) 128x128), and the battle's Menu tab beside it (1145, 211, 256x64; R1 / Start open and close
// the menu): with a controller in use, neither is focused.
bool is_battle_back(const Button &b) {
    if (!g_onscreen_only) return false;
    if (b.cx > 1200.0f && b.cy < 300.0f && b.w <= 140.0f) return true;
    return std::fabs(b.cx - 1145.0f) < 24.0f && std::fabs(b.cy - 211.0f) < 24.0f && b.w > 200.0f && b.h < 100.0f;
}
// Whether navigation may focus b: with a controller in use, not Back, a battle menu's return arrow or the page arrows
// (B and L1 / R1 do their job).
bool navigable(const Button &b) {
    if (save_pages_nav_is_arrow(b.ssae)) return false;  // the Load / Save screens' page arrows: Left / Right turn
    return !back_by_controller() || (!is_back_button(b) && !is_battle_back(b) && !is_page_arrow(b));
}

// The first key press focuses the top-left button, skipping Back when there is anything else. In a battle it is the
// left end of the bottom row (the battle menu's End Turn, Use Item, ... icons at y 615; the Menu tab sits at the right
// edge), and on its other screens the westmost button, the top one of a column (Valkyrie on "Who will use?", the
// first item of the item list).
const Button *first_button() {
    const Button *best = nullptr;
    if (g_onscreen_only) {
        for (const Button &b : g_buttons) {
            if (b.cy < 560.0f || !navigable(b)) continue;
            if (best == nullptr || b.cx < best->cx) best = &b;
        }
        if (best != nullptr) return best;
        for (const Button &b : g_buttons) {
            if (!navigable(b) || is_battle_back(b) || (is_back_button(b) && g_buttons.size() > 1)) continue;
            if (best == nullptr) {
                best = &b;
                continue;
            }
            const bool same_column = std::fabs(b.cx - best->cx) < 0.5f * std::fmin(b.w, best->w);
            if (same_column ? b.cy < best->cy : b.cx < best->cx) best = &b;
        }
        if (best != nullptr) return best;
    }
    for (const Button &b : g_buttons) {
        if (is_back_button(b) && g_buttons.size() > 1) continue;
        if (!navigable(b)) continue;
        if (best == nullptr || before(b, *best)) best = &b;
    }
    return best;
}

const Button *step_order(const Button &from, bool forward) {
    const Button *best = nullptr;
    for (const Button &b : g_buttons) {
        if (b.ssae == from.ssae || !navigable(b)) continue;
        const bool after = forward ? before(from, b) : before(b, from);
        if (!after) continue;
        if (best == nullptr || (forward ? before(b, *best) : before(*best, b))) best = &b;
    }
    if (best != nullptr) return best;
    for (const Button &b : g_buttons) {  // wrap around
        if (!navigable(b)) continue;
        if (best == nullptr || (forward ? before(b, *best) : before(*best, b))) best = &b;
    }
    return best;
}

// Nearest button on the side of a direction, with distance across the axis weighted twice (so a button straight
// ahead beats a closer one off to the side in a grid). Wraps to the farthest button on the other side when nothing lies in that direction.
int opposite(int dir) { return dir == 1 ? 2 : dir == 2 ? 1 : dir == 3 ? 4 : 3; }

// True when b overlaps from across the direction of travel (same row for left/right, same column for up/down).
bool in_beam(const Button &from, const Button &b, int dir) {
    if (dir == 3 || dir == 4) return std::fabs(b.cy - from.cy) < 0.5f * (b.h + from.h);
    return std::fabs(b.cx - from.cx) < 0.5f * (b.w + from.w);
}

const Button *step_direction(const Button &from, int dir) {
    // Reversing the last move returns to the button it came from (New Game -> Down -> Up -> Down lands where it was).
    if (g_nav.came_from != nullptr && g_nav.came_dir != 0 && dir == opposite(g_nav.came_dir)) {
        if (const Button *back = find(g_nav.came_from)) {
            const float along = (back->cx - from.cx) * (dir == 3 ? -1.0f : dir == 4 ? 1.0f : 0.0f) +
                                (back->cy - from.cy) * (dir == 1 ? -1.0f : dir == 2 ? 1.0f : 0.0f);
            if (along > 0) return back;
        }
    }
    // The settings pages' Next Page (bottom right): Up goes to the list's last item (the list scrolls to it), not to
    // the Back button straight above it. The rows' switches lie left of it.
    if (dir == 1 && camp_settings_nav_is_next_page(from.ssae)) {
        const Button *row = nullptr;
        for (const Button &b : g_buttons) {
            if (b.ssae == from.ssae || !navigable(b) || b.cy < 120.0f || b.cx > from.cx - 0.5f * from.w) continue;
            if (row == nullptr || b.cy > row->cy) row = &b;
        }
        if (row != nullptr) return row;
    }
    const float ux = dir == 3 ? -1.0f : dir == 4 ? 1.0f : 0.0f;
    const float uy = dir == 1 ? -1.0f : dir == 2 ? 1.0f : 0.0f;  // y grows downwards
    const Button *best = nullptr;
    float bestCost = 0;
    for (const Button &b : g_buttons) {
        if (b.ssae == from.ssae || !navigable(b)) continue;
        const float dx = b.cx - from.cx, dy = b.cy - from.cy;
        const float along = dx * ux + dy * uy;
        const float across = std::fabs(dx * uy - dy * ux);
        if (along <= 0) continue;
        // Buttons in the beam come first, nearest row/column first; among the rest, distance across counts double.
        const float cost = in_beam(from, b, dir) ? along + 0.5f * across : 100000.0f + along + 2 * across;
        if (best == nullptr || cost < bestCost) {
            best = &b;
            bestCost = cost;
        }
    }
    if (best != nullptr) return best;
    for (const Button &b : g_buttons) {
        if (b.ssae == from.ssae || !navigable(b)) continue;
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

// The button just blurred: its release plays the press animation backwards from the last frame (+0xa3 set, frame
// shown = count - 1 - played), which would run through the highlight a second time. Its played count is advanced so
// the release starts from the frame it was held on.
const void *g_blurred = nullptr;
int g_blurred_wait = 0;  // cursor updates since the blur without the release starting
// A button's animation state just before navigation pressed it (+0x98 frames played, +0xa3 reverse), to put back on
// blur: Settings shows the chosen text speed as a press animation held at its end.
struct Rest {
    const void *ssae = nullptr;
    float played = 0;
    unsigned char reverse = 1;
    std::int32_t anim = 0;   // +0x38 the animation shown
    std::int32_t shown = 0;  // +0x9c the frame shown
};
// Key-lock buttons (+0x28: a choice in a row, as Settings' text speed and Gamepad) lock themselves (+0x29) on release:
// that is how the game marks the choice. Navigation must not let a blurred one see a release.
bool key_lock(const unsigned char *s) { return s[0x28] != 0; }
bool locked_choice(const unsigned char *s) { return s[0x28] != 0 && s[0x29] != 0; }
constexpr unsigned long kSetAnimeInfo = 0x2e7398UL;
Rest g_focus_rest, g_blurred_rest;

// The navigation key held down, for Left/Right repeating on a volume bar and Up/Down moving through a list (host key
// repeats are not passed on).
int g_held_action = 0;
std::chrono::steady_clock::time_point g_held_since;
int g_held_repeats = 0;
constexpr int kRepeatDelayMs = 350;
constexpr int kRepeatEveryMs = 40;

// Left/Right still held on a volume bar past the repeat delay: one more step every kRepeatEveryMs.
void repeat_held_adjust(const void *focus_ssae) {
    if (g_held_action != 3 && g_held_action != 4) return;
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() -
                                                                          g_held_since).count();
    if (ms < kRepeatDelayMs) return;
    const int due = 1 + static_cast<int>((ms - kRepeatDelayMs) / kRepeatEveryMs);
    if (g_held_repeats >= due) return;
    g_held_repeats = due;
    settings_nav_adjust(focus_ssae, g_held_action);
}
// Up/Down still held past kMoveDelayMs: the focus moves on every kMoveEveryMs (through a list, scrolling it to follow),
// as Sound Mode's track arrows repeat. Returns the direction to move (1 up, 2 down), or 0.
constexpr int kMoveDelayMs = 250;
constexpr int kMoveEveryMs = 75;
int repeat_held_move() {
    if (g_held_action != 1 && g_held_action != 2) return 0;
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() -
                                                                          g_held_since).count();
    if (ms < kMoveDelayMs) return 0;
    const int due = 1 + static_cast<int>((ms - kMoveDelayMs) / kMoveEveryMs);
    if (g_held_repeats >= due) return 0;
    g_held_repeats = due;
    return g_held_action;
}
float held_frame(const unsigned char *s);

void continue_release_from_hold() {
    if (g_blurred == nullptr) return;
    if (find(g_blurred) == nullptr) {  // screen changed
        g_blurred = nullptr;
        return;
    }
    auto *s = static_cast<unsigned char *>(const_cast<void *>(g_blurred));
    if (s[0x1c] == 0) {  // no automatic press animation (see hold_press_animation): left to the game
        g_blurred = nullptr;
        return;
    }
    const float skip = (rd<std::int32_t>(s, 0x94) - 1) - held_frame(s);
    if (s[0xa3] == 0 || s[0xa0] == 0) {  // release not started yet
        // Buttons that act on touch-down (Settings' text speed) never start their release by themselves: after a
        // few updates it is started here, backwards from the held frame.
        if (++g_blurred_wait < 6 || held_frame(s) < 0) return;
        if (g_blurred_rest.ssae == g_blurred && g_blurred_rest.reverse == 0 && g_blurred_rest.played > 0) {
            wr<float>(s, 0x98, g_blurred_rest.played);  // it was shown pressed (selected): back to that
            s[0xa3] = 0;
            s[0xa0] = 0;
        } else {
            s[0xa3] = 1;
            s[0xa0] = 1;
            wr<float>(s, 0x98, skip);
        }
        g_blurred = nullptr;
        return;
    }
    if (held_frame(s) >= 0 && rd<float>(s, 0x98) < skip) wr<float>(s, 0x98, skip);
    g_blurred = nullptr;
}

void move_focus(const Button *to, int dir = 0) {
    if (to == nullptr || to->ssae == g_nav.focus) return;
    // Entering a row of choices from elsewhere (another row, or the first key press) lands on the row's current choice,
    // so moving through the row does not change it; Left/Right within the row then select.
    if (key_lock(static_cast<const unsigned char *>(to->ssae))) {
        const Button *from = find(g_nav.focus);
        const bool same_row = from != nullptr && key_lock(static_cast<const unsigned char *>(from->ssae)) &&
                              std::fabs(from->cy - to->cy) < 10.0f;
        if (!same_row) {
            for (const Button &b : g_buttons) {
                if (std::fabs(b.cy - to->cy) < 10.0f && locked_choice(static_cast<const unsigned char *>(b.ssae))) {
                    to = &b;
                    break;
                }
            }
            if (to->ssae == g_nav.focus) return;
        }
    }
    auto *old = static_cast<unsigned char *>(const_cast<void *>(g_nav.focus));
    if (old != nullptr && key_lock(old) && (g_nav.phase == Phase::Hold || g_nav.phase == Phase::Press)) {
        // Let go without a release (which would lock it as the choice) and put back how it looked before.
        if (!locked_choice(old)) {
            old[0x10] = 0;
            wr<std::int32_t>(old, 0x14, 0);
            if (g_focus_rest.ssae == old) {
                if (rd<std::int32_t>(old, 0x38) != g_focus_rest.anim) lift_fcall(kSetAnimeInfo, old, g_focus_rest.anim);
                wr<float>(old, 0x98, g_focus_rest.played);
                wr<std::int32_t>(old, 0x9c, g_focus_rest.shown);
                old[0xa3] = g_focus_rest.reverse;
                old[0xa0] = 0;
            }
        }
    } else if (g_nav.focus != nullptr && g_nav.phase == Phase::Hold) {
        g_blurred = g_nav.focus;
        g_blurred_wait = 0;
        g_blurred_rest = g_focus_rest;
    }
    g_nav.came_from = g_nav.focus;
    g_nav.came_dir = dir;
    g_nav.focus = to->ssae;
    g_nav.phase = Phase::Gap;  // no touch for a moment: the old button plays its release without acting on it
    g_nav.delay = kFocusDelay;
    g_nav.chime = true;
    g_nav.parked = false;
    g_nav.confirm_after_press = false;
    g_nav.side_hold = 0;
    // A choice in a row of options (text speed, Gamepad, difficulty: key-lock buttons) or a Movie Gallery tile is
    // selected as soon as it is focused: tapped once, as a press and release, unless it already is the chosen one.
    if (to != nullptr) {
        const auto *t = static_cast<const unsigned char *>(to->ssae);
        if ((key_lock(t) && !locked_choice(t)) || movie_gallery_nav_is_tile(to->ssae)) {
            g_nav.confirm_after_press = true;
            g_nav.chime = false;  // the game plays its own sound for the selection
        }
    }
    if (!settings_nav_reveal(to->ssae, to->cy, to->h) && !valkyrie_settings_pages_reveal(to->ssae)) {
        scroll_nav_reveal(to->ssae, to->cy, to->h);
    }
}

// The frame the press animation is held on (see kHoldShare), or -1 when the animation is too short.
float held_frame(const unsigned char *s) {
    const int count = rd<std::int32_t>(s, 0x94);
    if (count < 2) return -1.0f;
    return std::floor((count - 1) * kHoldShare * 2.0f) / 2.0f;
}

// Holds the focused button's press animation part-way (see kHoldShare). StInfoSSAE: +0x94 frame count, +0x98 frames
// played (float), +0xa0 playing.
void hold_press_animation(const void *ssae) {
    auto *s = static_cast<unsigned char *>(const_cast<void *>(ssae));
    if (s[0x1c] == 0) return;  // no automatic press animation: its animation shows something else (a switch's knob)
    const float at = held_frame(s);
    if (at < 0) return;
    if (rd<float>(s, 0x98) >= at) {
        wr<float>(s, 0x98, at);
        s[0xa0] = 0;
    }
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

void clear_slot0(unsigned char *cursor);

void write_slot0(unsigned char *cursor, const Button &b, bool trig, bool push, bool release) {
    float hold_x = b.cx;
    switch (settings_nav_hold_x(b.ssae, &hold_x)) {
        case 2:  // a volume bar is touched only while Left/Right move it
            clear_slot0(cursor);
            return;
        case 3:  // that touch starts
            trig = push = true;
            release = false;
            g_touch_ok = true;
            break;
        case 1:
            trig = release = false;
            push = true;
            g_touch_ok = true;
            break;
        default:
            if (release || g_nav.side_hold != 0) g_touch_ok = true;  // released, or held on purpose (Left/Right)
            break;
    }
    const std::int32_t x = static_cast<std::int32_t>(std::lround(hold_x));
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

// CSprSSBP::StInfoSSAE::IsTrigger (ELF 0x2e8044; generated/0x3e8044.c is excluded): active (+6), touch bound (+5) and
// triggered this frame (+0xd). Some buttons act on touch-down (Settings' text speed and switches); navigation presses
// the focused button as soon as focus arrives, so for it a trigger counts only on the confirm frame.
namespace {
const void *g_trigger_ok = nullptr;
std::vector<const void *> g_back_hidden;  // Back buttons hidden while a controller is in use
Button g_last_focus{};                    // the focused button as last seen
}  // namespace

// CSprSSBP::StInfoSSAE::IsTouch (lift/ccursor_sprite_predicates_port.cpp) asks this. Navigation keeps a touch on the
// focused button only to show focus; screens that act while a button is held (Sound Mode's arrows step a song every
// 5 frames) must not see it. The touch counts on confirm and while a volume bar is being moved.
void pad_nav_note_query(const void *ssae) { g_queried[ssae] = g_tick; }

bool pad_nav_touch_counts(const void *ssae) {
    if (!g_nav.active || ssae != g_nav.focus) return true;
    return g_touch_ok;
}

bool CSprSSBP_StInfoSSAE_IsTrigger(StInfoSSAE *info) {
    const auto *self = reinterpret_cast<const unsigned char *>(info);
    pad_nav_note_query(self);
    if (self[6] == 0 || self[5] == 0) return false;
    if (g_nav.active && self == g_nav.focus) return self == g_trigger_ok;
    return self[0xd] != 0;
}

static lift_fn_register lift_reg_stinfo_is_trigger(
    0x2e8044UL, reinterpret_cast<void *>(static_cast<bool (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_IsTrigger)));

// CSprSSBP::StInfoSSAE::IsLongTap (ELF 0x2e80bc): touch bound (+0x5), active (+0x6) and held long (+0xf). Navigation
// shows focus by holding the button's touch, which the game would take as a long tap: the battle item list opened the
// item's detail window (CMenuBattleItemProp, with its own Use button) on every item focused for about a second.
bool CSprSSBP_StInfoSSAE_IsLongTap(StInfoSSAE *info) {
    const auto *self = reinterpret_cast<const unsigned char *>(info);
    if (self[6] == 0 || self[5] == 0) return false;
    if (g_long_tap_req != nullptr && self == g_long_tap_req) {  // Y / Triangle on the focused button
        g_long_tap_req = nullptr;
        return true;
    }
    if (g_nav.active && self == g_nav.focus) return false;
    return self[0xf] != 0;
}

// Controller Y / Triangle in a menu (src/game_main.cpp): the focused button counts as long-tapped the next time the
// game asks (the item lists' "tap and hold for details"). False when nothing is focused.
bool valkyrie_pad_nav_long_tap() {
    if (!g_nav.active || g_nav.focus == nullptr || find(g_nav.focus) == nullptr) return false;
    g_long_tap_req = g_nav.focus;
    return true;
}

static lift_fn_register lift_reg_stinfo_is_long_tap(
    0x2e80bcUL, reinterpret_cast<void *>(static_cast<bool (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_IsLongTap)));

namespace {
// Confirm on the focused button: released now if it is held, else pressed first (after a previous confirm left it
// unpressed, or when focus just arrived).
void confirm_focus() {
    if (g_nav.phase == Phase::Hold || g_nav.phase == Phase::Press) {
        if (g_nav.phase == Phase::Press) g_nav.confirm_after_press = true;
        else g_nav.phase = Phase::Release;
        return;
    }
    g_nav.parked = false;
    g_nav.chime = false;
    g_nav.phase = Phase::Press;
    g_nav.confirm_after_press = true;
}

// Left (3) / Right (4) acting on the focused button instead of moving: 1 press it, 2 nothing to do (already off/on),
// 3 hold it touched until the key is let go, 0 move the focus as usual.
int nav_side_press(const void *ssae, int dir) {
    if (const int r = settings_nav_switch(ssae, dir)) return r;
    return sound_mode_nav_arrow(ssae, dir) ? 3 : 0;
}
}  // namespace

// CSprSSBP::StInfoSSAE::Clean is about to reset this button, or its CSprSSBP to free it (lift/ssae_clean_port.cpp).
// Every pointer kept to it goes, so nothing reads or writes the button after its screen is gone.
void pad_nav_forget(const void *ssae) {
    if (ssae == nullptr) return;
    auto drop = [ssae](std::vector<Button> &v) {
        v.erase(std::remove_if(v.begin(), v.end(), [ssae](const Button &b) { return b.ssae == ssae; }), v.end());
    };
    drop(g_seen);
    drop(g_buttons);
    g_queried.erase(ssae);
    g_first_seen.erase(ssae);
    g_focus_stack.erase(std::remove(g_focus_stack.begin(), g_focus_stack.end(), ssae), g_focus_stack.end());
    g_back_hidden.erase(std::remove(g_back_hidden.begin(), g_back_hidden.end(), ssae), g_back_hidden.end());
    if (g_nav.focus == ssae) g_nav.focus = nullptr;
    if (g_nav.came_from == ssae) g_nav.came_from = nullptr;
    if (g_blurred == ssae) g_blurred = nullptr;
    if (g_focus_rest.ssae == ssae) g_focus_rest = Rest{};
    if (g_blurred_rest.ssae == ssae) g_blurred_rest = Rest{};
    if (g_long_tap_req == ssae) g_long_tap_req = nullptr;
    if (g_trigger_ok == ssae) g_trigger_ok = nullptr;
    if (g_last_focus.ssae == ssae) g_last_focus = Button{};
}

// Called by Lib_SceneManager::update right after CCursor::Action.
void pad_nav_apply_cursor() {
    // While navigation holds a press, some menus (Settings' scroll list) stop asking the other buttons isHit, so the
    // previous frame's buttons are kept and updated with the ones seen. Otherwise the list is just this frame's.
    const bool holding = g_nav.active && (g_nav.phase == Phase::Press || g_nav.phase == Phase::Hold ||
                                          g_nav.phase == Phase::Release);
    if (holding) {
        for (const Button &b : g_seen) {
            bool known = false;
            for (Button &k : g_buttons) {
                if (k.ssae == b.ssae) {
                    k = b;
                    known = true;
                    break;
                }
            }
            if (!known) g_buttons.push_back(b);
        }
    } else {
        g_buttons.swap(g_seen);
    }
    // The buttons the game asked about since the last update. A button kept from earlier (while a press is held) may
    // belong to a screen that has closed and been freed, so only these are written to.
    std::vector<const void *> live;
    for (const Button &b : holding ? g_seen : g_buttons) live.push_back(b.ssae);
    g_seen.clear();
    // A pop-up dialog (CommonDialog) on screen: only its buttons are navigated, not the screen's behind it.
    common_dialog_nav_install();
    if (std::any_of(g_buttons.begin(), g_buttons.end(),
                    [](const Button &b) { return common_dialog_nav_button(b.ssae, nullptr); })) {
        g_buttons.erase(std::remove_if(g_buttons.begin(), g_buttons.end(),
                                       [](const Button &b) { return !common_dialog_nav_button(b.ssae, nullptr); }),
                        g_buttons.end());
    }
    ++g_tick;
    // Buttons the game asked about lately; the others (a menu left underneath) are not navigated to. A button the
    // game has not asked about since a newer button appeared (a new screen opened while the one left plays its
    // closing animation, still hit-tested) is dropped after kStaleBehind updates instead of kQueryWindow: the new
    // screen's first choice was focused only a second after it opened. (Not relative to the busiest button: a
    // tutorial page is asked about only now and then while its Back button is asked about every update.)
    {
        constexpr unsigned kStaleBehind = 20;  // cursor updates
        for (const Button &b : g_buttons) g_first_seen.emplace(b.ssae, g_tick);
        bool any = false;
        unsigned newest = 0;  // when the newest button the game has asked about appeared
        for (const Button &b : g_buttons) {
            auto q = g_queried.find(b.ssae);
            if (q != g_queried.end() && g_tick - q->second <= kQueryWindow) {
                any = true;
                newest = std::max(newest, g_first_seen[b.ssae]);
            }
        }
        if (any) {
            g_buttons.erase(std::remove_if(g_buttons.begin(), g_buttons.end(),
                                           [newest](const Button &b) {
                                               auto q = g_queried.find(b.ssae);
                                               if (q == g_queried.end() || g_tick - q->second > kQueryWindow) return true;
                                               return q->second < newest && g_tick - q->second > kStaleBehind;
                                           }),
                            g_buttons.end());
        }
        if (g_first_seen.size() > 4096) g_first_seen.clear();
        if (g_queried.size() > 4096) g_queried.clear();
    }
    g_trigger_ok = nullptr;
    g_touch_ok = false;
    settings_nav_tick(g_nav.active && (g_nav.phase == Phase::Gap || g_nav.phase == Phase::Idle));
    // The Movie Gallery opens with its first tile focused (and so selected), whatever input is in use.
    if (const void *d = movie_gallery_nav_default()) {
        if (const Button *b = find(d)) {
            movie_gallery_nav_default_taken();
            g_nav = Nav{};
            g_nav.active = true;
            move_focus(b);
            g_nav.chime = false;
        }
    }
    // Sound Mode opens with its Play button focused when a controller is connected.
    if (const void *d = sound_mode_nav_default()) {
        if (const Button *b = find(d)) {
            sound_mode_nav_default_taken();
            if (g_controller) {
                g_nav = Nav{};
                g_nav.active = true;
                move_focus(b);
                g_nav.chime = false;
            }
        }
    }
    // The Load / Save screens: after Left / Right past the end of the tab row turned the page, the new page's tab.
    if (const void *d = save_pages_nav_default()) {
        if (const Button *b = find(d)) {
            save_pages_nav_default_taken();
            if (g_nav.active) {
                g_nav.came_from = nullptr;
                move_focus(b);
            }
        }
    }
    // With a controller the menus' Back button is not drawn (StInfoSSAE +0x6f alpha, as the field's buttons fade);
    // without one it is put back.
    {
        std::vector<const void *> now;
        bool any_back = false;
        for (const Button &b : g_buttons) {
            if (!is_back_button(b) || g_onscreen_only) continue;
            any_back = true;
            if (std::find(live.begin(), live.end(), b.ssae) == live.end()) {
                if (std::find(g_back_hidden.begin(), g_back_hidden.end(), b.ssae) != g_back_hidden.end()) now.push_back(b.ssae);
                continue;
            }
            auto *bs = static_cast<unsigned char *>(const_cast<void *>(b.ssae));
            if (back_by_controller()) {
                bs[0x6f] = 0;
                now.push_back(b.ssae);
            } else if (std::find(g_back_hidden.begin(), g_back_hidden.end(), b.ssae) != g_back_hidden.end()) {
                bs[0x6f] = 0xff;
            }
        }
        g_back_hidden.swap(now);
        // The menu closed: no Back for a while (30 cursor updates, a quarter of a second, so a frame between two
        // screens does not count).
        static int without_back = 0;
        without_back = any_back || g_onscreen_only ? 0 : without_back + 1;
        if (without_back > 30) g_show_back = false;
    }
    if (!g_nav.active) {
        settings_nav_focus(nullptr);
        return;
    }
    auto *cursor = *reinterpret_cast<unsigned char **>(lift_load(&PTR_s_pInstance_00bc1f68, 0, 8));
    if (cursor == nullptr) return;
    if (std::getenv("VALKYRIE_NAV_TRACE") != nullptr && g_tick % 40 == 0) {
        auto q = g_queried.find(g_nav.focus);
        std::fprintf(stderr, "nav: tick %u, %zu buttons, focus %p found %d queried %d ago, phase %d parked %d\n", g_tick,
                     g_buttons.size(), g_nav.focus, find(g_nav.focus) != nullptr,
                     q == g_queried.end() ? -1 : static_cast<int>(g_tick - q->second), static_cast<int>(g_nav.phase),
                     g_nav.parked);
    }
    continue_release_from_hold();

    const Button *focus = find(g_nav.focus);
    // A frame with no buttons at all (the game skipped its hit tests) keeps the focus where it was; it is dropped
    // only when other buttons show and it is not among them (the screen changed).
    static std::vector<const void *> focus_screen;  // the buttons on screen while the focus was last seen
    static int empty_updates = 0;
    empty_updates = g_buttons.empty() ? empty_updates + 1 : 0;
    if (focus == nullptr && g_nav.focus != nullptr && empty_updates > 0 && empty_updates <= 8 &&
        g_last_focus.ssae == g_nav.focus) {
        g_buttons.push_back(g_last_focus);  // up to 8 cursor updates (4 frames); a longer gap means the buttons left
        focus = &g_buttons.back();
    }
    // The focused button alone stopped being hit-tested while the rest of the screen stayed (the selected Movie
    // Gallery tile is not hit-tested while it is selected): the focus is kept as long as every other button is
    // unchanged, instead of being dropped (which let the screen's first button take it, so the highlight jumped back).
    if (focus == nullptr && g_nav.focus != nullptr && !g_buttons.empty() && g_last_focus.ssae == g_nav.focus &&
        g_buttons.size() + 1 >= focus_screen.size()) {
        bool same = true;
        for (const Button &b : g_buttons) {
            same = same && std::find(focus_screen.begin(), focus_screen.end(), b.ssae) != focus_screen.end();
        }
        if (same) {
            g_buttons.push_back(g_last_focus);
            focus = &g_buttons.back();
        }
    }
    // Another button took the focused one's place (same centre and size: the Movie Gallery's selection frame over
    // the tile just selected): the focus moves to it, so it does not fall back to the screen's first button.
    int kept = 0;
    for (const Button &b : g_buttons) {
        kept += std::find(focus_screen.begin(), focus_screen.end(), b.ssae) != focus_screen.end() ? 1 : 0;
    }
    if (focus == nullptr && g_nav.focus != nullptr && g_last_focus.ssae == g_nav.focus &&
        kept * 4 >= static_cast<int>(g_buttons.size()) * 3) {  // the rest of the screen stayed
        for (const Button &b : g_buttons) {
            if (std::fabs(b.cx - g_last_focus.cx) < 2.0f && std::fabs(b.cy - g_last_focus.cy) < 2.0f &&
                std::fabs(b.w - g_last_focus.w) < 2.0f && std::fabs(b.h - g_last_focus.h) < 2.0f && navigable(b)) {
                g_nav.focus = b.ssae;
                focus = &b;
                break;
            }
        }
    }
    if (focus != nullptr && focus->ssae == g_nav.focus) {
        focus_screen.clear();
        for (const Button &b : g_buttons) focus_screen.push_back(b.ssae);
    }
    // Cursor updates the same buttons have been on screen (positions settled), for the auto focus.
    {
        static std::vector<const void *> last;
        static std::vector<float> last_pos;
        std::vector<const void *> now;
        std::vector<float> pos;
        for (const Button &b : g_buttons) {
            now.push_back(b.ssae);
            pos.push_back(b.cx + 1000.0f * b.cy);
        }
        g_settled = !now.empty() && now == last && pos == last_pos ? g_settled + 1 : 0;
        if (now != last) g_set_changed_tick = g_tick;
        last.swap(now);
        last_pos.swap(pos);
    }
    int action = g_nav.pending;
    g_nav.pending = 0;
    if (action == 0 && g_loop_retry != 0 && --g_loop_retry_wait <= 0) {
        action = g_loop_retry;
        g_loop_retry = 0;
    }
    int side_press = 0;
    // Battle character choice ("Who will use?", "Who will change?": the party's name plates, 226x60): a direction
    // focuses the character on that side (Up the topmost, Left the westmost, Down the lowest, Right the eastmost)
    // instead of stepping to a neighbour.
    if (action >= 1 && action <= 4 && g_onscreen_only) {
        const Button *pick = nullptr;
        int plates = 0;
        bool only_plates = true;
        for (const Button &b : g_buttons) {
            if (!navigable(b) || is_battle_back(b) || is_back_button(b)) continue;
            if (std::fabs(b.w - 226.0f) > 3.0f || std::fabs(b.h - 60.0f) > 3.0f) {
                only_plates = false;
                break;
            }
            ++plates;
            if (pick == nullptr || (action == 1 && b.cy < pick->cy) || (action == 2 && b.cy > pick->cy) ||
                (action == 3 && b.cx < pick->cx) || (action == 4 && b.cx > pick->cx)) {
                pick = &b;
            }
        }
        if (only_plates && plates >= 2 && pick != nullptr) {
            move_focus(pick, action);
            focus = find(g_nav.focus);
            action = 0;
        }
    }
    if (focus == nullptr) {
        if (g_nav.focus != nullptr && std::getenv("VALKYRIE_NAV_TRACE") != nullptr)
            std::fprintf(stderr, "nav: focus %p lost (%zu buttons, action %d)\n", g_nav.focus, g_buttons.size(), action);
        if (g_nav.focus != nullptr && !g_buttons.empty()) {
            g_focus_stack.erase(std::remove(g_focus_stack.begin(), g_focus_stack.end(), g_nav.focus), g_focus_stack.end());
            g_focus_stack.push_back(g_nav.focus);
            if (g_focus_stack.size() > kFocusStackMax) g_focus_stack.erase(g_focus_stack.begin());
        }
        g_nav.focus = nullptr;
        // Back on a screen left earlier: its button is focused (and highlighted) again. Not while a movie plays: the
        // Movie Gallery's tiles stay behind the movie, and focusing one selects it, which ends the movie.
        const bool movie = valkyrie_movie_playing();
        for (std::size_t i = movie ? 0 : g_focus_stack.size(); i-- > 0;) {
            if (const Button *b = find(g_focus_stack[i])) {
                if (!navigable(*b)) break;
                g_focus_stack.resize(i);
                move_focus(b);
                g_nav.chime = false;
                focus = find(g_nav.focus);
                break;
            }
        }
        if (focus == nullptr && action != 0 && !movie) {
            move_focus(first_button());  // the first key press focuses the first button
            focus = find(g_nav.focus);
        }
        // A screen or dialog that opens while the keys / controller are in use (Data, a Yes / No confirmation) gets
        // its first choice focused once its buttons have settled (kAutoFocusUpdates), when it has two or more.
        if (focus == nullptr && action == 0 && !movie && g_auto_focus && g_nav.active && g_settled >= kAutoFocusUpdates) {
            int choices = 0;
            for (const Button &b : g_buttons) choices += navigable(b) && !is_back_button(b) ? 1 : 0;
            if (choices >= 2) {
                if (std::getenv("VALKYRIE_NAV_TRACE") != nullptr)
                    std::fprintf(stderr, "nav: auto focus %u updates after the buttons changed\n", g_tick - g_set_changed_tick);
                move_focus(first_button());
                g_nav.chime = false;
                focus = find(g_nav.focus);
            }
        }
    } else if ((action == 3 || action == 4) && settings_nav_adjust(focus->ssae, action)) {
        // Left/Right changed a volume bar; the held touch follows (write_slot0).
        if (g_nav.parked) {
            g_nav.parked = false;
            g_nav.phase = Phase::Hold;
        }
    } else if ((action == 3 || action == 4) && (side_press = nav_side_press(focus->ssae, action)) != 0) {
        // Left/Right on a switch (off / on) or a Sound Mode track arrow (previous / next): pressed like a confirm.
        if (side_press == 1) confirm_focus();
        if (side_press == 3) {  // a track arrow: touched for as long as the key is held (the game repeats)
            g_nav.parked = false;
            g_nav.chime = false;
            g_nav.confirm_after_press = false;
            g_nav.side_hold = action;
            if (g_nav.phase != Phase::Hold) g_nav.phase = Phase::Press;
        }
    } else if ((action >= 1 && action <= 4) || action == 6 || action == 7) {
        // The player scrolled the focused button's list out of view (wheel, stick, drag): the key focuses the first
        // button in view (top row, then leftmost), so the list does not jump back.
        float top, bottom, left, right;
        const Button *visible = nullptr;
        if (scroll_nav_first_visible_pending(focus->ssae, &top, &bottom, &left, &right) &&
            !(focus->cy - focus->h / 2 >= top && focus->cy + focus->h / 2 <= bottom)) {
            for (const Button &b : g_buttons) {
                if (b.cy - b.h / 2 < top || b.cy + b.h / 2 > bottom || b.cx < left || b.cx > right) continue;
                if (!scroll_nav_same_list(focus->ssae, b.ssae)) continue;
                if (visible == nullptr || b.cy < visible->cy - 1 || (std::fabs(b.cy - visible->cy) <= 1 && b.cx < visible->cx))
                    visible = &b;
            }
        }
        // Left / Right past the end of the Load / Save screens' tab row turns the page instead (the new page's tab is
        // focused once it is turned, above).
        const bool turned = visible == nullptr && (action == 3 || action == 4) && save_pages_nav_edge(focus->ssae, action);
        const Button *to = visible == nullptr && action <= 4 && !turned ? step_direction(*focus, action) : nullptr;
        // Up / Down with no further row of a recycled-row list in view: the list moves a row and the move is tried
        // again once it has (the rows are laid out again at its next update).
        const bool onward = to != nullptr && scroll_nav_same_list(focus->ssae, to->ssae) &&
                            (action == 2 ? to->cy > focus->cy + 1 : to->cy < focus->cy - 1);
        if (visible == nullptr && (action == 1 || action == 2) && !onward &&
            scroll_nav_loop_step(focus->ssae, action == 2 ? 1 : -1, focus->h)) {
            g_loop_retry = action;
            g_loop_retry_wait = 4;
        } else if (turned) {
        } else if (visible != nullptr) move_focus(visible);
        else if (action <= 4) move_focus(to, action);
        else move_focus(step_order(*focus, action == 6));
    } else if (action == 5) {
        // Load / Save screens: confirm on the selected (green) tab presses Load / Save (focus moves to it).
        if (const void *t = save_pages_nav_confirm_target(focus->ssae)) {
            if (const Button *b = find(t)) move_focus(b);
        }
        confirm_focus();
    } else if (action == 0) {
        repeat_held_adjust(focus->ssae);
        if (const int dir = repeat_held_move()) {
            // A held key stops at the end of the list; a fresh press still wraps round.
            const Button *to = step_direction(*focus, dir);
            const bool onward = to != nullptr && (dir == 2 ? to->cy > focus->cy : to->cy < focus->cy);
            if (onward) move_focus(to, dir);
        }
    }
    focus = find(g_nav.focus);
    if (focus != nullptr) g_last_focus = *focus;
    settings_nav_focus(focus != nullptr ? focus->ssae : nullptr);
    static const bool trace = std::getenv("VALKYRIE_NAV_TRACE") != nullptr;
    if (trace && action != 0) {
        std::fprintf(stderr, "nav: action %d, %zu buttons, focus %p\n", action, g_buttons.size(), g_nav.focus);
        for (const Button &b : g_buttons) {
            const auto *bs = static_cast<const unsigned char *>(b.ssae);
            std::fprintf(stderr, "nav:   %c %p centre (%.0f, %.0f) size %.0fx%.0f prio %.0f drawn %d disp %d\n",
                         b.ssae == g_nav.focus ? '*' : ' ', b.ssae, b.cx, b.cy, b.w, b.h, rd<float>(bs, 0x44), bs[0xa1],
                         bs[0x4]);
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
        if (g_nav.came_from != nullptr) {
            const unsigned char *o = static_cast<const unsigned char *>(g_nav.came_from);
            std::fprintf(stderr, "navst:   old cnt %d play %d frame %.2f start %d count %d flags %d/%d/%d anim %d/%d/%d\n",
                         rd<std::int32_t>(o, 0x14), o[0xa0], rd<float>(o, 0x98), rd<std::int32_t>(o, 0x9c),
                         rd<std::int32_t>(o, 0x94), o[0xa2], o[0xa3], o[0x29], rd<std::int32_t>(o, 0x20),
                         rd<std::int32_t>(o, 0x24), rd<std::int32_t>(o, 0x38));
        }
    }

    switch (g_nav.phase) {
        case Phase::Idle:
        case Phase::Gap:
            clear_slot0(cursor);
            if (g_nav.parked) break;  // after a confirm the button stays unpressed until the next key
            if (g_nav.phase == Phase::Gap && g_nav.delay > 0) {
                --g_nav.delay;
                break;
            }
            g_nav.phase = Phase::Press;
            break;
        case Phase::Press:
            if (locked_choice(static_cast<const unsigned char *>(focus->ssae))) {
                // Already the chosen one (shown pressed): not pressed again, so it keeps that look.
                if (g_nav.chime) lift_fcall(kMenuSoundPlay, 2);
                g_nav.chime = false;
                clear_slot0(cursor);
                g_nav.phase = Phase::Hold;
                break;
            }
            if (g_nav.chime) {
                // CMenuManager::SoundPlay(2) (ELF 0x327878): winData/SE001, the click the menus play when a tab or
                // toggle is first touched (1 = SE004 back, 0 = SE003 confirm).
                lift_fcall(kMenuSoundPlay, 2);
                g_nav.chime = false;
            }
            {
                const auto *s = static_cast<const unsigned char *>(focus->ssae);
                g_focus_rest = Rest{focus->ssae, rd<float>(s, 0x98), s[0xa3], rd<std::int32_t>(s, 0x38),
                                    rd<std::int32_t>(s, 0x9c)};
            }
            write_slot0(cursor, *focus, true, true, false);
            g_nav.phase = Phase::Hold;
            break;
        case Phase::Hold:
            if (g_nav.confirm_after_press) {
                g_nav.confirm_after_press = false;
                g_nav.phase = Phase::Release;
                write_slot0(cursor, *focus, false, true, false);
                break;
            }
            if (locked_choice(static_cast<const unsigned char *>(focus->ssae))) {
                clear_slot0(cursor);
                break;
            }
            write_slot0(cursor, *focus, false, true, false);
            hold_press_animation(focus->ssae);
            break;
        case Phase::Release:
            write_slot0(cursor, *focus, false, false, true);
            g_trigger_ok = focus->ssae;  // buttons that act on touch-down (IsTrigger) act now, on confirm
            // Not pressed again: a clicked button is left un-highlighted (it stays so when its screen comes back).
            g_nav.phase = Phase::Idle;
            g_nav.parked = true;
            break;
    }
}

// Host input (src/game_main.cpp): a navigation action (1 up, 2 down, 3 left, 4 right, 5 confirm, 6 next, 7 previous).
// Returns true when the menus have touchable buttons, so the key is used for navigation.
bool valkyrie_pad_nav_action(int action) {
    // While a movie plays the keys are not navigation (the screen underneath keeps its buttons): Return / Back tap
    // the movie (src/game_main.cpp).
    if (g_buttons.empty() || valkyrie_movie_playing()) return false;
    // Debounce: the same action again within 80 ms is taken as switch bounce or a chattering stick and dropped
    // (the key is still consumed so it does not reach the game pad).
    static int last_action = 0;
    static std::chrono::steady_clock::time_point last_time;
    const auto now = std::chrono::steady_clock::now();
    if (action == last_action && now - last_time < std::chrono::milliseconds(80)) return true;
    last_action = action;
    last_time = now;
    g_held_action = action;
    g_held_since = now;
    g_held_repeats = 0;
    g_nav.active = true;
    g_nav.pending = action;
    return true;
}

// True while the screen has touch buttons (the menus), so controller B is used as Back.
bool valkyrie_pad_nav_has_buttons() { return !g_buttons.empty() && !valkyrie_movie_playing(); }

// Set every frame by the host: true while a battle runs (see g_onscreen_only).
void valkyrie_pad_nav_set_onscreen_only(bool on) { g_onscreen_only = on; }

// Set every frame by the host: whether a game controller is connected (see g_controller).
void valkyrie_pad_nav_set_controller(bool on) { g_controller = on; }
void valkyrie_pad_nav_set_auto_focus(bool on) { g_auto_focus = on; }
// The focused button while navigating by key / controller, else null (lift/dlc_board_focus_port.cpp).
const void *valkyrie_pad_nav_focus_if_active() { return g_nav.active ? g_nav.focus : nullptr; }
// Set by the host on every key, click or touch: whether it came from a game controller (see g_show_back).
void valkyrie_pad_nav_input_from_controller(bool controller) { g_show_back = !controller; }

// The floating previous (side -1) / next (side 1) page arrow at the screen's left / right edge, vertically centred
// (the Voice Collection play page): its centre, in the view_w x view_h game area, for PageUp / PageDown and L1 / R1 to tap.
bool valkyrie_pad_nav_side_arrow(int side, int view_w, int view_h, float *x, float *y) {
    const Button *best = nullptr;
    for (const Button &b : g_buttons) {
        const bool at_edge = side < 0 ? b.cx < view_w * 0.1f : b.cx > view_w * 0.9f;
        if (!at_edge || std::fabs(b.cy - view_h / 2.0f) > view_h / 6.0f) continue;
        if (best == nullptr || std::fabs(b.cy - view_h / 2.0f) < std::fabs(best->cy - view_h / 2.0f)) best = &b;
    }
    if (best == nullptr) return false;
    *x = best->cx;
    *y = best->cy;
    return true;
}

// Sound Mode's previous (side -1) / next (side 1) track arrow, when the screen is up and the arrow is hit-tested: its
// centre in the game area, for L1 / L2 and R1 / R2 to tap (each tap steps one track).
const void *sound_mode_nav_track_arrow(int side);  // lift/sound_mode_nav_port.cpp
bool valkyrie_pad_nav_sound_arrow(int side, float *x, float *y) {
    const void *arrow = sound_mode_nav_track_arrow(side);
    if (arrow == nullptr) return false;
    for (const Button &b : g_buttons) {
        if (b.ssae != arrow) continue;
        *x = b.cx;
        *y = b.cy;
        return true;
    }
    return false;
}

// A row of tab buttons near the top of the screen (the camp Use Item menu: Usable Items / Equipment / Artifacts): two
// or more buttons of the same height on one line, evenly spaced. The selected tab is not a button (the game does not
// hit-test it), so it shows as the gap in the row. Slots seen are remembered per row (by its height and line), so the
// gap is found when the selected tab is at either end too; before that an end slot that would not fit on the screen
// is not taken. Side -1 / 1: the centre of the tab before / after the selected one, for L1 / L2 and R1 / R2 to tap.
bool valkyrie_pad_nav_tab(int side, int view_w, float *x, float *y) {
    std::vector<const Button *> row;
    for (const Button &b : g_buttons) {
        if (b.cy > 200.0f || b.cy < 60.0f || b.h > 80.0f || b.w < 120.0f || is_back_button(b)) continue;
        if (!row.empty() && (std::fabs(b.cy - row[0]->cy) > 4.0f || std::fabs(b.h - row[0]->h) > 4.0f)) continue;
        row.push_back(&b);
    }
    if (row.size() < 2) return false;
    std::sort(row.begin(), row.end(), [](const Button *a, const Button *b) { return a->cx < b->cx; });
    float pitch = 1e9f;
    for (std::size_t i = 1; i < row.size(); ++i) pitch = std::min(pitch, row[i]->cx - row[i - 1]->cx);
    // The tabs sit edge to edge, so the pitch is about a tab's width: two tabs a pitch apart for two widths have the
    // selected one between them.
    float wmin = 1e9f, wmax = 0.0f;
    for (const Button *b : row) {
        wmin = std::min(wmin, b->w);
        wmax = std::max(wmax, b->w);
    }
    if (pitch > 1.6f * wmax) pitch /= 2;
    if (pitch < wmin * 0.85f || pitch > wmax * 1.3f) return false;
    // Every gap must be one or two pitches (one missing tab at most).
    int gaps = 0;
    for (std::size_t i = 1; i < row.size(); ++i) {
        const float n = (row[i]->cx - row[i - 1]->cx) / pitch;
        if (std::fabs(n - 1.0f) < 0.1f) continue;
        if (std::fabs(n - 2.0f) < 0.1f && ++gaps == 1) continue;
        return false;
    }
    struct Strip { float cy, h; std::vector<float> slots; };
    static std::vector<Strip> strips;
    Strip *strip = nullptr;
    for (Strip &st : strips) {
        if (std::fabs(st.cy - row[0]->cy) < 4.0f && std::fabs(st.h - row[0]->h) < 4.0f) strip = &st;
    }
    if (strip == nullptr) {
        strips.push_back(Strip{row[0]->cy, row[0]->h, {}});
        strip = &strips.back();
    }
    const auto add_slot = [&](float cx) {
        for (float s : strip->slots) {
            if (std::fabs(s - cx) < pitch * 0.25f) return;
        }
        strip->slots.push_back(cx);
    };
    for (const Button *b : row) add_slot(b->cx);
    if (gaps == 1) {
        for (std::size_t i = 1; i < row.size(); ++i) {
            if ((row[i]->cx - row[i - 1]->cx) / pitch > 1.5f) add_slot((row[i]->cx + row[i - 1]->cx) / 2);
        }
    }
    std::sort(strip->slots.begin(), strip->slots.end());
    // The selected slot: a remembered slot with no button now.
    float selected = -1e9f;
    for (float s : strip->slots) {
        bool has = false;
        for (const Button *b : row) has = has || std::fabs(b->cx - s) < pitch * 0.25f;
        if (!has) selected = s;
    }
    if (selected < -1e8f) {
        // Not seen yet: the end slot that fits on the screen (the first one when both do).
        const float half = row[0]->w / 2, left = row.front()->cx - pitch, right = row.back()->cx + pitch;
        if (left - half >= 0.0f) selected = left;
        else if (right + half <= view_w) selected = right;
        else return false;
        add_slot(selected);
        std::sort(strip->slots.begin(), strip->slots.end());
    }
    const float target = selected + side * pitch;
    for (const Button *b : row) {
        if (std::fabs(b->cx - target) < pitch * 0.25f) {
            *x = b->cx;
            *y = b->cy;
            return true;
        }
    }
    return false;  // already the first / last tab
}

// The touch button nearest the bottom-right corner of the view_w x view_h game area, if one is in its lower-right
// quarter (the map screen's layer button): its centre, for R3 to tap.
bool valkyrie_pad_nav_corner_button(int view_w, int view_h, float *x, float *y) {
    const Button *best = nullptr;
    for (const Button &b : g_buttons) {
        if (b.cx < view_w * 0.6f || b.cy < view_h * 0.6f) continue;
        if (best == nullptr || b.cx + b.cy > best->cx + best->cy) best = &b;
    }
    if (best == nullptr) return false;
    *x = best->cx;
    *y = best->cy;
    return true;
}

// A navigation key was let go (host input): stops its repeat.
void valkyrie_pad_nav_key_up(int action) {
    if (action == g_held_action) g_held_action = 0;
    if (g_nav.side_hold != 0 && action == g_nav.side_hold) {
        g_nav.side_hold = 0;
        if (g_nav.phase == Phase::Hold) g_nav.phase = Phase::Release;
        else if (g_nav.phase == Phase::Press) g_nav.confirm_after_press = true;
    }
}

// The battle menu opened while the keys or a controller are in use (R1 / Start reached the game, not the navigation):
// navigation starts afresh, so its first button (End Turn) is focused once the icons settle (auto focus).
void valkyrie_pad_nav_menu_opened() {
    g_nav = Nav{};
    g_nav.active = true;
    g_focus_stack.clear();
}

// A real touch or mouse click: touch input takes over again.
void valkyrie_pad_nav_touch() {
    if (!g_nav.active) return;
    g_nav = Nav{};
    g_focus_stack.clear();
}

// The C name the generated StInfoSSAE::Action (lift/generated/0x3e4924.c) links to.
unsigned long CSprSSBP_StInfoSSAE_isHit(StInfoSSAE *self, int *touch, int *x, int *y) {
    return static_cast<unsigned long>(ssae_is_hit(reinterpret_cast<unsigned char *>(self), touch, x, y));
}

static lift_fn_register lift_reg_ssae_is_hit(0x2e7dccUL, reinterpret_cast<void *>(&ssae_is_hit));
