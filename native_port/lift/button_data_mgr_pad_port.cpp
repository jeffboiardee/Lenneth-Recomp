// Field choice lists ("Exit to World Map?" Yes / No and the other select menus of field messages): a
// WindowManager::ButtonDataMgr button list that the game drives from the pad itself. ButtonDataMgr::updateButton
// (ELF 0x3ada94) moves its cursor (+44, -1 = none) with CJoyPad up / down, shows it while +48 is set (the highlighted
// button's textures are chosen from both on every update), and presses the cursor's button on CJoyPad 5 (circle).
//
// The translation (generated/0x4ada94.c, excluded in CMakeLists.txt) is compiled here and wrapped:
//  - while the keys or a controller are in use in a pad scene, a list that has just appeared with no cursor shown
//    gets its first button highlighted (as a first Down press would), so the choice is visible as soon as it opens;
//  - a direction held since before the list appeared does not move its cursor until it is let go;
//  - each call is noted, so game_main swaps controller A and B on their way to the pad while a list is up (the list
//    confirms on circle, which the controller's B reaches; the other menus confirm on A).
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace button_data_mgr_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace button_data_mgr_generated
#define lift_fn_register button_data_mgr_generated::no_register
#include "native_port/lift/generated/0x4ada94.c"
#undef lift_fn_register

// game_main.cpp: a pad scene outside battles; *keys_in_use: the keys or a controller (not touch / mouse) are in use.
bool valkyrie_field_select_scene(bool *keys_in_use);

namespace {

int g_frame = 0;               // host frames (valkyrie_field_select_new_frame)
int g_last_frame = -1000;      // frame this list was last updated
const void *g_last_list = nullptr;
int g_select_frame = -1000;    // frame a list was last updated in a pad scene

constexpr int kNewListGap = 15;  // frames without this list: it was closed and opened again
int g_fresh_frame = -1000;  // frame the current list appeared
bool g_highlighted = false;  // the current list has had its first button highlighted
// A direction already held when the list appeared (walking into a field exit with Down) would move its cursor at
// once by the pad's key repeat: CJoyPad::IsRepeat (ELF 0x2eec00; the list asks 0 up, 2 down) answers no for it
// inside updateButton until it is let go (CJoyPad::IsPush, 0x2eee98).
void *g_orig_is_repeat = nullptr;
bool g_in_update = false;
unsigned g_held_at_open = 0;  // bit i: CJoyPad direction i was held when the list appeared, and still is

bool pad_push(int i) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return (lift_call_args<lift_x01>(0x2eee98UL, static_cast<std::uint64_t>(i)).a & 1) != 0;  // CJoyPad::IsPush
}

lift_x01 hook_is_repeat(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                        uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                        double d7) {
    if (g_in_update && a0 < 32 && (g_held_at_open & (1u << a0)) != 0) return lift_x01{0, 0};
    using Fn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                            double, double, double, double, double, double, double);
    return reinterpret_cast<Fn>(g_orig_is_repeat)(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}

void install_is_repeat() {
    static bool done = false;
    if (done) return;
    done = true;
    auto &table = lift_fn_table();
    auto it = table.find(0x2eec00UL);
    if (it == table.end()) return;
    g_orig_is_repeat = it->second;
    it->second = reinterpret_cast<void *>(&hook_is_repeat);
}

const void *g_forced_list = nullptr;  // the list whose cursor was shown here (not by an Up / Down press)
int g_forced_cursor = -1;

lift_x01 button_data_mgr_update_button(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                                       uint64_t a6, uint64_t a7, double d0, double d1, double d2, double d3, double d4,
                                       double d5, double d6, double d7) {
    auto *self = reinterpret_cast<unsigned char *>(a0);
    const bool fresh = self != g_last_list || g_frame - g_last_frame > kNewListGap;
    g_last_list = self;
    g_last_frame = g_frame;
    install_is_repeat();
    if (fresh) {
        g_fresh_frame = g_frame;
        g_highlighted = false;
        g_held_at_open = 0;
        for (int i : {0, 2})
            if (pad_push(i)) g_held_at_open |= 1u << i;
    }
    for (int i : {0, 2})
        if ((g_held_at_open & (1u << i)) != 0 && !pad_push(i)) g_held_at_open &= ~(1u << i);
    bool keys = false;
    if (self != nullptr && valkyrie_field_select_scene(&keys)) {
        unsigned char *begin = nullptr, *end = nullptr;
        std::memcpy(&begin, self + 8, 8);
        std::memcpy(&end, self + 16, 8);
        int cursor = 0;
        std::memcpy(&cursor, self + 44, 4);
        const long count = begin != nullptr && end > begin ? (end - begin) / 0x48 : 0;
        if (count >= 2) g_select_frame = g_frame;  // a choice (not a single button)
        static const bool trace = std::getenv("VALKYRIE_TRACE_SELECT") != nullptr;
        static int traced_count = -1;
        if (trace && (fresh || count != traced_count)) {
            std::fprintf(stderr, "select: frame %d list %p count %ld cursor %d keys %d\n", g_frame, static_cast<void *>(self), count, cursor, keys);
        }
        traced_count = static_cast<int>(count);
        // Some lists (a question with Yes / No in the message box, e.g. "Will you offer up the artifact to Lord Odin?")
        // are updated before their buttons exist, or have the cursor cleared by the game once the text is out (a
        // 3 s window after the list appeared missed long questions), so this applies for as long as the list is up.
        // Whenever the list's cursor is not shown: no cursor (keys and controllers never clear it,
        // so this only undoes the game's own reset), or a cursor the game placed (Yes in "Exit to World Map?") with
        // its display flag (+48) off, which the game sets only on an Up / Down press. A cursor the player moved is
        // shown already and stays where it is.
        if (keys && (cursor < 0 || self[48] == 0) && count >= 2) {
            if (cursor < 0 || cursor >= count) cursor = 0;
            std::memcpy(self + 44, &cursor, 4);
            self[48] = 1;
            if (trace) std::fprintf(stderr, "select: frame %d highlighted the first of %ld%s\n", g_frame, count, g_highlighted ? " (again)" : "");
            g_highlighted = true;
            g_forced_list = self;
            g_forced_cursor = cursor;
        }
    }
    g_in_update = true;
    const lift_x01 r = asm_3ada94(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    g_in_update = false;
    // updateButton changes a button's textures only when the cursor or its display flag changes during the call
    // (an Up / Down press), so a cursor shown from here never got the highlighted look. Until the player moves the
    // cursor (the game then redraws both buttons itself), the cursor's button gets the select textures here.
    if (self != nullptr && self == g_forced_list) {
        int cursor = -1;
        std::memcpy(&cursor, self + 44, 4);
        unsigned char *begin = nullptr, *end = nullptr;
        std::memcpy(&begin, self + 8, 8);
        std::memcpy(&end, self + 16, 8);
        unsigned char *e = begin != nullptr ? begin + 0x48L * cursor : nullptr;
        std::int32_t type = -1;
        if (e != nullptr && cursor >= 0 && e + 0x48 <= end) std::memcpy(&type, e + 12, 4);
        if (cursor != g_forced_cursor || self[48] == 0 || type != 0 || e[8] == 0) {
            g_forced_list = nullptr;  // moved by the player, or the list changed: the game's own textures from here
        } else {
            static const unsigned long kSelect[3] = {0x8e647fUL, 0x8e64a7UL, 0x8e64cfUL};  // msg_btn_sel_l / _c / _r
            for (int i = 0; i < 3; ++i) {
                std::uint64_t sprite = 0;
                std::memcpy(&sprite, e + 16 + 8 * i, 8);
                if (sprite == 0) continue;
                lift_x8_pass = 0;
                lift_sp_pass = 0;
                lift_call_args<lift_x01>(0x3a90d4UL, sprite, static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(
                                                                 &LIFT_DATA_AT(kSelect[i]))));  // FSprite::changeTexture
            }
        }
    }
    return r;
}

}  // namespace

void valkyrie_field_select_new_frame() { ++g_frame; }
// A field choice list was updated this frame or the one before.
bool valkyrie_field_select_open() { return g_frame - g_select_frame <= 1; }

static lift_fn_register lift_reg_button_data_mgr_update_button(0x3ada94UL,
                                                               reinterpret_cast<void *>(&button_data_mgr_update_button));
