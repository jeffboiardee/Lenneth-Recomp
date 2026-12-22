// Field choice lists ("Exit to World Map?" Yes / No and the other select menus of field messages): a
// WindowManager::ButtonDataMgr button list that the game drives from the pad itself. ButtonDataMgr::updateButton
// (ELF 0x3ada94) moves its cursor (+44, -1 = none) with CJoyPad up / down, shows it while +48 is set (the highlighted
// button's textures are chosen from both on every update), and presses the cursor's button on CJoyPad 5 (circle).
//
// The translation (generated/0x4ada94.c, excluded in CMakeLists.txt) is compiled here and wrapped:
//  - while the keys or a controller are in use in a pad scene, a list that has just appeared with no cursor shown
//    gets its first button highlighted (as a first Down press would), so the choice is visible as soon as it opens;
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
// How long after a list appears its first button may still be highlighted: some lists (a question with Yes / No in
// the message box, e.g. "Will you offer up the artifact to Lord Odin?") are updated before their buttons exist or
// have the cursor cleared by the game once the text is out, so the first update alone is not enough.
constexpr int kHighlightWindow = 180;  // host frames (3 s)
int g_fresh_frame = -1000;  // frame the current list appeared
bool g_highlighted = false;  // the current list has had its first button highlighted

lift_x01 button_data_mgr_update_button(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                                       uint64_t a6, uint64_t a7, double d0, double d1, double d2, double d3, double d4,
                                       double d5, double d6, double d7) {
    auto *self = reinterpret_cast<unsigned char *>(a0);
    const bool fresh = self != g_last_list || g_frame - g_last_frame > kNewListGap;
    g_last_list = self;
    g_last_frame = g_frame;
    if (fresh) {
        g_fresh_frame = g_frame;
        g_highlighted = false;
    }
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
        // Within the window, whenever the list's cursor is not shown: no cursor (keys and controllers never clear it,
        // so this only undoes the game's own reset), or a cursor the game placed (Yes in "Exit to World Map?") with
        // its display flag (+48) off, which the game sets only on an Up / Down press. A cursor the player moved is
        // shown already and stays where it is.
        if (keys && g_frame - g_fresh_frame <= kHighlightWindow && (cursor < 0 || self[48] == 0) && count >= 2) {
            if (cursor < 0 || cursor >= count) cursor = 0;
            std::memcpy(self + 44, &cursor, 4);
            self[48] = 1;
            if (trace) std::fprintf(stderr, "select: frame %d highlighted the first of %ld%s\n", g_frame, count, g_highlighted ? " (again)" : "");
            g_highlighted = true;
        }
    }
    return asm_3ada94(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}

}  // namespace

void valkyrie_field_select_new_frame() { ++g_frame; }
// A field choice list was updated this frame or the one before.
bool valkyrie_field_select_open() { return g_frame - g_select_frame <= 1; }

static lift_fn_register lift_reg_button_data_mgr_update_button(0x3ada94UL,
                                                               reinterpret_cast<void *>(&button_data_mgr_update_button));
