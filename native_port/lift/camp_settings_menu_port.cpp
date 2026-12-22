// Camp settings pages: vp-settings.json switches in the camp's Options menu, shown with the Extras screen's slide
// toggles.
//
// The button reads "Cheats & More". Title > Options gets one too: the Extras slot, switched off there, switched on and moved below Achievements.
//
// Camp > Options gets a "Cheats & More" button in the free place right of Licenses. It is the menu's own hidden
// button slot 2 (CMenuOption +0x100: the bookstore / cloud button, hidden in the camp by InitCamp), shown, moved and
// relabelled: its label art (part camp_txt_list_invo) is hidden and a text part of our own is added on the button
// body (StInfoSSAE::AddFont with a text slot configured as setFontConfig would, then SetString).
//
// Pressing it opens the Extras screen (CMenuDLC) in settings mode: for that one CMenuOption::update the button sits in
// the Extras button's slot (+0x110), so the game's own code builds the CMenuDLC, which the constructor hook marks.
// In settings mode:
//   CMenuDLC::getItemInfo (ELF 0x335bd8)      fills the five rows (StItemInfo at +0xf0, 40 bytes each: +0 / +8 / +0x10
//                                             the board's three strings, +0x18 shown, +0x1c on) from the current page;
//   CVPDataBase::IsCheatEnable (ELF 0x321e84) answers with the rows' values (the boards' switches, +0x84, are set from
//                                             it, by the DLC cheat flag each row stands for: table 0x8dded0);
//   CMenuDLC::SetCheatEnableUpdate (0x3366d8) writes the rows to vp-settings.json and applies them, in place of the
//                                             DLC cheat flags (called when the screen closes);
//   CMenuDLC::modeItem (0x336ddc)             turns "Purchase Extras" (+0x68 slot 6) into "Next Page".
// Changes apply at once: the cheats read their switches live (vp_settings_game_port.cpp, cheat_unlock_port.cpp), as do
// the gallery unlocks (collection_unlock_port.cpp) and the voice folders.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/src/host_window.h"
#include "native_port/src/vp_settings.h"

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;
extern "C" void CSprSSBP_StInfoSSAE_SetString(long, const char *, ...);

int valkyrie_target_fps();                // app_delegate_port.cpp
void valkyrie_set_target_fps(int fps);    // app_delegate_port.cpp
void valkyrie_unlock_cheats_refresh();    // cheat_unlock_port.cpp
void valkyrie_collection_unlock_apply();  // collection_unlock_port.cpp
bool valkyrie_cheat_win_enabled();        // vp_settings_game_port.cpp

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);
#define LIFT_ARGS                                                                                                  \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, double, \
        double, double, double, double, double, double, double

lift_x01 call_orig(void *fn, uint64_t a0, uint64_t a1 = 0, uint64_t a2 = 0, uint64_t a3 = 0, uint64_t a4 = 0,
                   uint64_t a5 = 0, uint64_t a6 = 0, uint64_t a7 = 0) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
}

void install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end()) {
        std::fprintf(stderr, "camp settings: nothing registered at 0x%lx\n", vaddr);
        return;
    }
    *orig = it->second;
    it->second = hook;
}

template <typename T>
void put(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}
template <typename T>
T get(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

const bool g_trace = std::getenv("VALKYRIE_TRACE_CAMPSET") != nullptr;

// ---- The pages ---------------------------------------------------------------------------------------------------

struct Row {
    const char *key;
    bool fallback;  // the value when the key is not in vp-settings.json
    const char *title;
    const char *text;
    bool (*get)() = nullptr;      // for settings that are not plain switches: the current value
    void (*set)(bool) = nullptr;  // ... and how to change it (also writes vp-settings.json)
};
struct Page {
    const char *title;
    Row rows[5];
    int count;
};

// Display rows: not plain switches.
bool fullscreen_get() { return host_window_is_fullscreen(); }
void fullscreen_set(bool on) {
    host_window_set_fullscreen(on);  // writes display.window_mode when a window exists
    if (fullscreen_get() != on) vp_settings_set_string("display.window_mode", on ? "borderless" : "windowed");
}
bool fps60_get() { return valkyrie_target_fps() == 60; }
void fps60_set(bool on) {
    valkyrie_set_target_fps(on ? 60 : 30);
    vp_settings_set_int("display.target_fps", on ? 60 : 30);
}
bool sharp_get() {
    std::string v;
    return vp_settings_string("display.filter", &v) && v == "sharp";
}
void sharp_set(bool on) { vp_settings_set_string("display.filter", on ? "sharp" : "nearest"); }
bool win_get() { return valkyrie_cheat_win_enabled(); }
void win_set(bool on) { vp_settings_set_bool("cheats.win_battle", on); }

const Page kPages[] = {
    {"Battle Cheats",
     {{"cheats.infinite_hp", false, "Never Die", "Nobody in the party can fall in battle."},
      {"cheats.unlimited_hp_mp_exp", false, "Unlimited DME, MP and EXP", "MP and the Exp. Orb stay full, and DME too."},
      {"cheats.win_battle", false, "Enable Win Button", "In battle, F9 or R3 wins at once.", win_get, win_set}},
     3},
    {"Unlocks",
     {{"cheats.unlock_all_characters", false, "All Einherjar", "Every einherjar joins. Saves keep your party."},
      {"cheats.unlock_all_abilities", false, "All Abilities", "Every skill at its top level. Saves keep yours."},
      {"cheats.unlock_all_items", false, "All Items", "99 of every item. Saves keep your inventory."},
      {"cheats.unlock_movie_gallery", true, "All Movies", "Unlock every movie in the Movie Gallery."},
      {"cheats.unlock_voice_gallery", true, "All Voice Lines", "Unlock every line in the Voice Collection."}},
     5},
    {"Voices and Display",
     {{"audio.undubbed_voices", false, "Custom Voices", "Your own voice files (custom-voices folder)."},
      {"audio.generated_voices", false, "Generated Voices", "Additional spoken voices for unvoiced lines."},
      {"display.window_mode", false, "Fullscreen", "Fill the screen (F11 also switches).", fullscreen_get,
       fullscreen_set},
      {"display.target_fps", false, "60 Frames per Second", "Smoother motion; the game keeps its speed.", fps60_get,
       fps60_set},
      {"display.filter", false, "Sharp Pixels", "Crisp, even pixels. Applied on game restart.", sharp_get, sharp_set}},
     5},
};
constexpr int kPageCount = sizeof kPages / sizeof kPages[0];

bool row_value(const Row &r) {
    if (r.get != nullptr) return r.get();
    bool on = r.fallback;
    vp_settings_bool(r.key, &on);
    return on;
}

// ---- Button labels -----------------------------------------------------------------------------------------------

constexpr unsigned long kAddFont = 0x2e7698UL;             // CSprSSBP::StInfoSSAE::AddFont(char const*, int, int, int)
constexpr unsigned long kSetPartVisible = 0x309664UL;      // ss::Player::setPartVisible(std::string const&, bool)
constexpr unsigned long kSetPos = 0x2e5d8cUL;              // StInfoSSAE::SetPos(float, float)
constexpr unsigned long kSetDisp = 0x2e7670UL;             // StInfoSSAE::SetDisp(bool)
constexpr unsigned long kSetAutoButtonAnime = 0x2e7fccUL;  // StInfoSSAE::SetAutoButtonAnime(int, bool)
constexpr unsigned long kSetPrio = 0x2e7644UL;             // StInfoSSAE::SetPrio(int)
constexpr unsigned long kSoundPlay = 0x327878UL;           // CMenuManager::SoundPlay(int)
constexpr unsigned long kUpdateItemList = 0x33622cUL;      // CMenuDLC::updateItemList()
constexpr unsigned long kIsTrigger = 0x2e8044UL;           // StInfoSSAE::IsTrigger (hand-ported in pad_nav_port.cpp)

void hide_part(void *btn, const char *part) {
    void *sprite = get<void *>(btn, 0x30);
    if (sprite == nullptr) return;
    void *player = get<void *>(sprite, 0x48);
    if (player == nullptr) return;
    lift_string name;
    std::memset(&name, 0, sizeof name);
    lift_string_assign(&name, part, std::strlen(part));
    lift_fcall(kSetPartVisible, player, &name, 0);
    if (name.lift_bytes[0] & 1) {
        void *heap = nullptr;
        std::memcpy(&heap, name.lift_bytes + 16, sizeof heap);
        std::free(heap);
    }
}

// A text label of our own on a button, centred on part `anchor` (the label becomes a child of that part's node, so
// the anchor must stay visible), with part `hide` (the label art) hidden. Returns the text slot index, or -1.
int label_button(void *btn, const char *anchor, const char *hide, const char *text, int size = 28,
                 unsigned colour = 0xff3a3a3au, bool edge = false, unsigned shadow = 0xffffffffu, int align = 1,
                 int dx = 0) {
    const int idx = get<int>(btn, 0x30d0);
    if (idx < 0 || idx >= 0x80) return -1;
    unsigned char *slot = static_cast<unsigned char *>(btn) + 0x8d0 + idx * 0x50;
    std::memset(slot + 0x10, 0, 0x40);
    put<int>(slot, 0x10, dx);
    put<int>(slot, 0x18, 0);  // font type
    put<int>(slot, 0x1c, size);
    put<int>(slot, 0x20, size);
    slot[0x24] = 1;                          // shadow
    slot[0x30] = edge ? 1 : 0;           // outline
    put<unsigned>(slot, 0x2c, shadow);   // shadow / outline colour
    put<unsigned>(slot, 0x38, colour);       // text colour, alpha in the top byte
    put<float>(slot, 0x3c, 1.0f);
    put<float>(slot, 0x40, 1.0f);
    put<int>(slot, 0x44, align);  // 0 left, 1 centred, 2 right
    put<int>(slot, 0x48, 1);
    if (lift_fcall(kAddFont, btn, anchor, 0, 0, 100) == 0) return -1;
    CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(btn), reinterpret_cast<const char *>(static_cast<long>(idx)),
                                  "%s", text);
    if (hide != nullptr) hide_part(btn, hide);
    return idx;
}

void dump_parts(const char *what, const void *btn) {
    if (btn == nullptr) return;
    const int n = get<int>(btn, 0x4c8);
    std::fprintf(stderr, "camp settings: %s %p parts:", what, btn);
    for (int k = 0; k < n && k < 64; ++k) {
        const char *name = get<const char *>(btn, 0x4d0 + 8 * k);
        std::fprintf(stderr, " %s", name != nullptr ? name : "-");
    }
    std::fprintf(stderr, " | pos %.0f,%.0f texts %d\n", get<float>(btn, 0x3c), get<float>(btn, 0x40),
                 get<int>(btn, 0x30d0));
}

// ---- Camp > Options ----------------------------------------------------------------------------------------------

constexpr unsigned long kOptBook = 0x100;     // slot 2: our button
constexpr unsigned long kOptExtras = 0x110;   // slot 4
constexpr unsigned long kOptLicense = 0x120;  // slot 6

void *g_orig_init_title = nullptr;
void *g_orig_init_camp = nullptr, *g_orig_option_update = nullptr, *g_orig_option_dtor = nullptr;
void *g_camp_options = nullptr;  // the camp's CMenuOption while it exists
bool g_pending = false;          // the next CMenuDLC is the settings page

bool released(const void *btn) {
    const auto *b = static_cast<const unsigned char *>(btn);
    return b != nullptr && b[6] != 0 && b[5] != 0 && b[0xc] != 0;  // StInfoSSAE::IsRelease
}

void show_button(void *btn, float x, float y) {
    lift_fcall(kSetPos, btn, x, y);
    lift_fcall(kSetDisp, btn, 1);
    lift_fcall(kSetAutoButtonAnime, btn, 1, 0);
    static_cast<unsigned char *>(btn)[5] = 1;
    static_cast<unsigned char *>(btn)[6] = 1;
    lift_fcall(kSetPrio, btn, 10120);
    label_button(btn, "camp_btn_list_l02", "camp_txt_list_invo", "Cheats & More", 32, 0xff2e2e3au);
}

lift_x01 hook_init_camp(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_init_camp, a0, a1, a2, a3, a4, a5, a6, a7);
    void *self = reinterpret_cast<void *>(a0);
    void *ours = get<void *>(self, kOptBook);
    void *extras = get<void *>(self, kOptExtras);
    void *license = get<void *>(self, kOptLicense);
    if (ours == nullptr || extras == nullptr || license == nullptr) return r;
    show_button(ours, get<float>(extras, 0x3c), get<float>(license, 0x40));
    g_camp_options = self;
    if (g_trace) dump_parts("options button", ours);
    return r;
}

// Title > Options: the Extras slot (+0x110, switched off there by InitTitle) is switched on, moved to the free
// place below Achievements (the Licenses slot's place, also unused on the title) and relabelled; the game's own
// update then opens the Extras screen for it, which the CMenuDLC constructor hook puts in settings mode.
void *g_title_options = nullptr;  // the title's CMenuOption while it exists

lift_x01 hook_init_title(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_init_title, a0, a1, a2, a3, a4, a5, a6, a7);
    void *self = reinterpret_cast<void *>(a0);
    void *ours = get<void *>(self, kOptExtras);
    void *left = get<void *>(self, 0xf8);       // slot 1, Settings: the left column
    void *license = get<void *>(self, kOptLicense);
    if (ours == nullptr || left == nullptr || license == nullptr) return r;
    show_button(ours, get<float>(left, 0x3c), get<float>(license, 0x40));
    g_title_options = self;
    if (g_trace) dump_parts("title options button", ours);
    return r;
}

lift_x01 hook_option_update(LIFT_ARGS) {
    void *self = reinterpret_cast<void *>(a0);
    if (self == g_title_options && released(get<void *>(self, kOptExtras))) {
        g_pending = true;  // the game opens the Extras screen
        const lift_x01 r = call_orig(g_orig_option_update, a0, a1, a2, a3, a4, a5, a6, a7);
        g_pending = false;
        if (g_trace) std::fprintf(stderr, "camp settings: Cheats & More pressed (title)\n");
        return r;
    }
    if (self != g_camp_options || !released(get<void *>(self, kOptBook))) {
        return call_orig(g_orig_option_update, a0, a1, a2, a3, a4, a5, a6, a7);
    }
    // Our button was pressed: let the game's Extras code run for it.
    void *ours = get<void *>(self, kOptBook);
    void *extras = get<void *>(self, kOptExtras);
    put(self, kOptBook, extras);
    put(self, kOptExtras, ours);
    g_pending = true;
    const lift_x01 r = call_orig(g_orig_option_update, a0, a1, a2, a3, a4, a5, a6, a7);
    put(self, kOptBook, ours);
    put(self, kOptExtras, extras);
    g_pending = false;
    if (g_trace) std::fprintf(stderr, "camp settings: Cheats & More pressed\n");
    return r;
}

lift_x01 hook_option_dtor(LIFT_ARGS) {
    if (reinterpret_cast<void *>(a0) == g_camp_options) g_camp_options = nullptr;
    if (reinterpret_cast<void *>(a0) == g_title_options) g_title_options = nullptr;
    return call_orig(g_orig_option_dtor, a0, a1, a2, a3, a4, a5, a6, a7);
}

// ---- The Extras screen in settings mode ---------------------------------------------------------------------------

constexpr unsigned long kItems = 0xf0;  // StItemInfo[5], 40 bytes each
constexpr unsigned long kItemSize = 0x28;
constexpr unsigned long kBoards = 0xc0;        // CDLCBoard*[5]
constexpr unsigned long kTopButtons = 0x68;    // StInfoSSAE*[9]: 1 back, 3-5 tabs, 6 Purchase Extras
constexpr unsigned long kRowFlags = 0x8dded0;  // u32[5]: the DLC cheat flag of each row

void *g_orig_dlc_ctor = nullptr, *g_orig_dlc_dtor = nullptr, *g_orig_get_item_info = nullptr;
void *g_orig_is_cheat = nullptr, *g_orig_cheat_update = nullptr, *g_orig_mode_item = nullptr;
void *g_dlc = nullptr;  // the CMenuDLC in settings mode
int g_page = 0;
bool g_values[5] = {};  // the current page's values as shown
int g_title_text = -1;  // the text slot of our title on the screen's title button

void show_title(void *dlc) {
    void *title = get<void *>(dlc, kTopButtons + 8 * 2);
    if (title == nullptr) return;
    char text[64];
    std::snprintf(text, sizeof text, "%s  (%d/%d)", kPages[g_page].title, g_page + 1, kPageCount);
    if (g_title_text < 0) {
        g_title_text = label_button(title, "root", "camp_title_sts", text, 36, 0xffffffffu, true,
                                    0xff3c2a1au, 0);
    } else {
        CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(title),
                                      reinterpret_cast<const char *>(static_cast<long>(g_title_text)), "%s", text);
    }
}

void fill_page(void *dlc) {
    const Page &pg = kPages[g_page];
    for (int i = 0; i < 5; ++i) {
        unsigned char *item = static_cast<unsigned char *>(dlc) + kItems + i * kItemSize;
        if (i < pg.count) {
            g_values[i] = row_value(pg.rows[i]);
            put(item, 0x0, pg.rows[i].title);
            put(item, 0x8, pg.rows[i].text);
            put(item, 0x10, "");
            put<int>(item, 0x18, 1);
            put<int>(item, 0x1c, g_values[i] ? 1 : 0);
        } else {
            g_values[i] = false;
            put<int>(item, 0x18, 0);
            put<int>(item, 0x1c, 0);
        }
    }
}

// The rows' switches into vp-settings.json, then applied.
void save_page(void *dlc) {
    const Page &pg = kPages[g_page];
    bool changed = false;
    for (int i = 0; i < pg.count; ++i) {
        const bool on = get<int>(static_cast<unsigned char *>(dlc) + kItems + i * kItemSize, 0x1c) != 0;
        if (on == row_value(pg.rows[i])) continue;
        if (pg.rows[i].set != nullptr) {
            pg.rows[i].set(on);
        } else {
            vp_settings_set_bool(pg.rows[i].key, on);
        }
        g_values[i] = on;
        changed = true;
        std::fprintf(stderr, "camp settings: %s %s\n", pg.rows[i].key, on ? "on" : "off");
    }
    if (!changed) return;
    valkyrie_unlock_cheats_refresh();
    valkyrie_collection_unlock_apply();
}

lift_x01 hook_dlc_ctor(LIFT_ARGS) {
    if (g_pending) {
        g_dlc = reinterpret_cast<void *>(a0);
        g_page = 0;
        g_pending = false;
    }
    const lift_x01 r = call_orig(g_orig_dlc_ctor, a0, a1, a2, a3, a4, a5, a6, a7);
    if (reinterpret_cast<void *>(a0) == g_dlc) {
        fill_page(g_dlc);
        lift_fcall(kUpdateItemList, g_dlc);
        g_title_text = -1;
        show_title(g_dlc);
        if (void *next = get<void *>(g_dlc, kTopButtons + 8 * 6)) {
            label_button(next, "btl_btn_cmd_frame", "camp_btn_txt_trans", "Next Page", 26);
        }
    }
    if (reinterpret_cast<void *>(a0) == g_dlc && g_trace) {
        for (int i = 0; i < 9; ++i) {
            char what[32];
            std::snprintf(what, sizeof what, "dlc top %d", i);
            dump_parts(what, get<void *>(reinterpret_cast<void *>(a0), kTopButtons + 8 * i));
        }
    }
    return r;
}

// The destructor calls SetCheatEnableUpdate, so settings mode ends after it.
lift_x01 hook_dlc_dtor(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_dlc_dtor, a0, a1, a2, a3, a4, a5, a6, a7);
    if (reinterpret_cast<void *>(a0) == g_dlc) g_dlc = nullptr;
    return r;
}

lift_x01 hook_get_item_info(LIFT_ARGS) {
    if (reinterpret_cast<void *>(a0) != g_dlc) return call_orig(g_orig_get_item_info, a0, a1, a2, a3, a4, a5, a6, a7);
    if (g_trace) {
        for (int i = 0; i < 5; ++i) {
            const unsigned char *item = static_cast<const unsigned char *>(g_dlc) + kItems + i * kItemSize;
            const char *s0 = get<const char *>(item, 0), *s1 = get<const char *>(item, 8),
                       *s2 = get<const char *>(item, 0x10);
            std::fprintf(stderr, "camp settings: item %d was [%s] [%s] [%s] %d %d\n", i, s0 ? s0 : "-",
                         s1 ? s1 : "-", s2 ? s2 : "-", get<int>(item, 0x18), get<int>(item, 0x1c));
        }
    }
    // The screen makes a board only for each row shown now: all five, so a later page with more rows has its boards;
    // the constructor hook then lays out the real page.
    fill_page(g_dlc);
    for (int i = 0; i < 5; ++i) {
        unsigned char *item = static_cast<unsigned char *>(g_dlc) + kItems + i * kItemSize;
        if (get<int>(item, 0x18) == 0) {
            put(item, 0x0, "");
            put(item, 0x8, "");
            put(item, 0x10, "");
            put<int>(item, 0x18, 1);
        }
    }
    return lift_x01{0, 0};
}

lift_x01 hook_is_cheat(LIFT_ARGS) {
    if (g_dlc != nullptr) {
        for (int i = 0; i < 5; ++i) {
            const auto flag = static_cast<uint32_t>(lift_load(&LIFT_DATA_AT(kRowFlags + 4 * i), 0, 4));
            if (static_cast<uint32_t>(a1) == flag) return lift_x01{g_values[i] ? 1u : 0u, 0};
        }
    }
    return call_orig(g_orig_is_cheat, a0, a1, a2, a3, a4, a5, a6, a7);
}

lift_x01 hook_cheat_update(LIFT_ARGS) {
    if (reinterpret_cast<void *>(a0) != g_dlc) return call_orig(g_orig_cheat_update, a0, a1, a2, a3, a4, a5, a6, a7);
    save_page(g_dlc);
    return lift_x01{0, 0};
}

// Next Page acts as the game's IsTrigger says (lift/pad_nav_port.cpp): for a tap, on touch-down; for keyboard and
// controller navigation, only on confirm (focusing it presses it, to show the focus, but does not count). The game's
// own modeItem then must not see the press (it would open the shop): the button is inactive for that call.
lift_x01 hook_mode_item(LIFT_ARGS) {
    void *self = reinterpret_cast<void *>(a0);
    auto *next = self == g_dlc ? static_cast<unsigned char *>(get<void *>(self, kTopButtons + 8 * 6)) : nullptr;
    if (next == nullptr || lift_fcall(kIsTrigger, next) == 0) {
        return call_orig(g_orig_mode_item, a0, a1, a2, a3, a4, a5, a6, a7);
    }
    save_page(self);
    g_page = (g_page + 1) % kPageCount;
    fill_page(self);
    for (int i = 0; i < 5; ++i) {
        if (void *board = get<void *>(self, kBoards + 8 * i)) {
            static_cast<unsigned char *>(board)[0x84] = g_values[i] ? 1 : 0;
        }
    }
    lift_fcall(kSoundPlay, 0);
    lift_fcall(kUpdateItemList, self);
    show_title(self);
    if (g_trace) std::fprintf(stderr, "camp settings: page %d (%s)\n", g_page, kPages[g_page].title);
    const unsigned char active = next[6];
    next[6] = 0;
    const lift_x01 r = call_orig(g_orig_mode_item, a0, a1, a2, a3, a4, a5, a6, a7);
    next[6] = active;
    return r;
}

}  // namespace

// For the pad navigation (lift/pad_nav_port.cpp): the settings pages' Next Page button.
bool camp_settings_nav_is_next_page(const void *ssae) {
    return g_dlc != nullptr && ssae != nullptr && ssae == get<void *>(g_dlc, kTopButtons + 8 * 6);
}

void valkyrie_camp_settings_frame() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    install(0x32c64cUL, &g_orig_init_title, reinterpret_cast<void *>(&hook_init_title));        // CMenuOption::InitTitle
    install(0x32c7fcUL, &g_orig_init_camp, reinterpret_cast<void *>(&hook_init_camp));          // CMenuOption::InitCamp
    install(0x32cd14UL, &g_orig_option_update, reinterpret_cast<void *>(&hook_option_update));  // CMenuOption::update
    install(0x32caa8UL, &g_orig_option_dtor, reinterpret_cast<void *>(&hook_option_dtor));      // CMenuOption::~
    install(0x3356b8UL, &g_orig_dlc_ctor, reinterpret_cast<void *>(&hook_dlc_ctor));            // CMenuDLC::CMenuDLC
    install(0x3363f8UL, &g_orig_dlc_dtor, reinterpret_cast<void *>(&hook_dlc_dtor));            // CMenuDLC::~
    install(0x335bd8UL, &g_orig_get_item_info, reinterpret_cast<void *>(&hook_get_item_info));  // getItemInfo
    install(0x321e84UL, &g_orig_is_cheat, reinterpret_cast<void *>(&hook_is_cheat));            // IsCheatEnable
    install(0x3366d8UL, &g_orig_cheat_update, reinterpret_cast<void *>(&hook_cheat_update));    // SetCheatEnableUpdate
    install(0x336ddcUL, &g_orig_mode_item, reinterpret_cast<void *>(&hook_mode_item));          // CMenuDLC::modeItem
}
