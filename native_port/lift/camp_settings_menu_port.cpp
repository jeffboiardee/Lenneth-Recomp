// Settings menus in Options (title screen and camp): vp-settings.ini switches shown with the Extras screen's slide
// toggles, as pages that "Next Page" (the Extras screen's "Purchase Extras" button) goes through.
//   Cheats & Unlocks: Battle Cheats, Unlocks, and Extras (the game's own DLC switches, run by its own code);
//   Display & Voices: Display (2 pages), Voices (Japanese Voices, Custom Voices; Generated Voices is hidden for now
//   and set in vp-settings.ini, audio.generated_voices; Undub switched on still turns it off).
// A row can also be a choice (Display Resolution, Aspect Ratio): its board shows a "Select" button (the board's own
// purchase button, +0x70, which settings mode never shows otherwise) in place of the switch, and the current value as
// its text. Select opens the choice's pages in the same screen, a row per value with the current one switched on;
// switching one on picks it, and Back (or cancel) returns to the page the choice came from.
//
// The buttons. Camp: the menu's hidden slot 2 (CMenuOption +0x100, the bookstore / cloud button) shown right of
// Licenses is Cheats & Unlocks; the Extras button (slot 4, +0x110) is relabelled Display & Voices. Title: InitTitle
// switches off the Extras and Licenses slots (+0x110, +0x120); both are switched on in the free row: Cheats & Unlocks
// left, Display & Voices right. A label: the label art (part camp_txt_list_invo) hidden and a text part of our own
// added on the button body (StInfoSSAE::AddFont with a text slot configured as setFontConfig would, then SetString).
//
// Pressing one opens the Extras screen (CMenuDLC) in settings mode: for that one CMenuOption::update the button sits in
// the Extras button's slot (+0x110), so the game's own code builds the CMenuDLC, which the constructor hook marks.
// In settings mode:
//   CMenuDLC::getItemInfo (ELF 0x335bd8)      fills the five rows (StItemInfo at +0xf0, 40 bytes each: +0 / +8 / +0x10
//                                             the board's title and two text lines, +0x18 shown, +0x1c on);
//   CVPDataBase::IsCheatEnable (ELF 0x321e84) answers with the rows' values (the boards' switches, +0x84, are set from
//                                             it, by the DLC cheat flag each row stands for: table 0x8dded0);
//   CMenuDLC::SetCheatEnableUpdate (0x3366d8) writes the rows to vp-settings.ini and applies them, in place of the
//                                             DLC cheat flags (called when the screen closes); the Extras page runs the
//                                             game's own;
//   CMenuDLC::modeItem (0x336ddc)             turns "Purchase Extras" (+0x68 slot 6) into "Next Page".
// Changes apply at once: the cheats read their switches live (vp_settings_game_port.cpp, cheat_unlock_port.cpp), as do
// the gallery unlocks (collection_unlock_port.cpp) and the voice folders.
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <unordered_map>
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
int valkyrie_modifier(const char *key);   // modifier_port.cpp
void pad_nav_forget(const void *ssae);    // pad_nav_port.cpp
extern "C" void fine_lib_AndroidManager_appTerminate(void);  // app_terminate_port.cpp
int valkyrie_achievement_count();                              // lib_game_center_port.cpp
int valkyrie_achievements_unlocked();
std::string valkyrie_achievement_label(int i);
bool valkyrie_achievement_unlocked(int i, std::string *date);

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

struct Choice {
    const char *value;  // as written to vp-settings.ini
    const char *label;  // the row's title
    const char *text;   // the row's text
};
struct Select {
    const char *title;  // the choice pages' title
    const Choice *choices;
    int count;
    std::string (*get)();                  // the current value
    void (*set)(const std::string &);      // ... and how to change it (also writes vp-settings.ini)
    int (*match)(const std::string &);     // the choice the current value stands for, or -1
};
struct Row {
    const char *key;
    bool fallback;  // the value when the key is not in vp-settings.ini
    const char *title;
    const char *text;
    bool (*get)() = nullptr;      // for settings that are not plain switches: the current value
    void (*set)(bool) = nullptr;  // ... and how to change it (also writes vp-settings.ini)
    const Select *select = nullptr;  // a choice: a Select button, the current value as the text
    bool slider = false;         // a 1-5 bar in place of the switch (key: an integer setting)
};
struct Page {
    const char *title;
    Row rows[5];
    int count;
    bool extras = false;  // the game's own Extras (DLC) switches, run by its own code
};
struct Menu {
    const char *label;  // on the Options button
    const Page *pages;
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
// Show Portraits: the game's own Face display setting (CVPDataBase +0x14, non-zero = on; the Settings screen keeps a
// copy at CMenuOptionEnv +0x288, settings_menu_port.cpp), saved to the system data as the Settings screen does when it
// closes (CMenuOptionEnv::~CMenuOptionEnv: updateConfig, then CVPSystemData::Save).
unsigned char *vp_db() {
    auto *slot = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(0xac0c98UL));  // CVPDataBase::s_pInstance
    return slot != nullptr ? *slot : nullptr;
}
bool portraits_get() {
    const unsigned char *db = vp_db();
    return db == nullptr || get<std::int32_t>(db, 0x14) != 0;
}
void portraits_set(bool on) {
    unsigned char *db = vp_db();
    if (db == nullptr) return;
    put<std::int32_t>(db, 0x14, on ? 1 : 0);
    auto *slot = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(0xac5e48UL));  // CVPSystemData::s_pInstance
    if (slot != nullptr && *slot != nullptr) lift_fcall(0x324648UL, *slot);         // CVPSystemData::Save
}
bool win_get() { return valkyrie_cheat_win_enabled(); }
void win_set(bool on) { vp_settings_set_bool("cheats.win_battle", on); }
// Undub (the Japanese voice track) and generated voices (English voices for silent lines) do not mix: switching one on
// switches the other off.
void undub_set(bool on) {
    vp_settings_set_bool("audio.undub", on);
    if (on) vp_settings_set_bool("audio.generated_voices", false);
}
[[maybe_unused]] void generated_set(bool on) {
    vp_settings_set_bool("audio.generated_voices", on);
    if (on) vp_settings_set_bool("audio.undub", false);
}

// Display Resolution: display.resolution; the height counts (the width follows the aspect ratio).
const Choice kResolutions[] = {
    {"1280x720", "1280 \u00d7 720", "HD."},
    {"1920x1080", "1920 \u00d7 1080", "Full HD."},
    {"1920x1200", "1920 \u00d7 1200", "WUXGA."},
    {"2560x1440", "2560 \u00d7 1440", "QHD."},
    {"3440x1440", "3440 \u00d7 1440", "Ultrawide QHD."},
    {"3840x2160", "3840 \u00d7 2160", "4K UHD."},
    {"5120x2880", "5120 \u00d7 2880", "5K."},
};
constexpr int kResolutionCount = sizeof kResolutions / sizeof kResolutions[0];
int resolution_match(const std::string &v) {
    for (int i = 0; i < kResolutionCount; ++i) {
        if (v == kResolutions[i].value) return i;
    }
    const int h = host_window_resolution_height();  // a height alone: the first size of that height
    for (int i = 0; i < kResolutionCount; ++i) {
        int w = 0, ch = 0;
        if (std::sscanf(kResolutions[i].value, "%dx%d", &w, &ch) == 2 && ch == h) return i;
    }
    return -1;
}
// Aspect Ratio: display.aspect.
const Choice kAspects[] = {
    {"auto", "Match display", "The shape of your screen."},
    {"4:3", "4:3", "The original's shape."},
    {"3:2", "3:2", ""},
    {"16:10", "16:10", ""},
    {"16:9", "16:9", "Widescreen."},
    {"21:9", "21:9", "Ultrawide."},
    {"32:9", "32:9", "Super ultrawide."},
};
constexpr int kAspectCount = sizeof kAspects / sizeof kAspects[0];
int aspect_match(const std::string &v) {
    for (int i = 0; i < kAspectCount; ++i) {
        if (v == kAspects[i].value) return i;
    }
    return -1;
}
// Texture Filtering: display.filter.
const Choice kFilters[] = {
    {"nearest", "Nearest", "Hard pixel edges."},
    {"sharp", "Sharp", "Crisp, even pixels."},
    {"bilinear", "Bilinear", "Smooth textures and stretch (default)."},
    {"2xsai", "2xSaI", "PS1 pixels smoothed along their edges."},
    {"eagle2x", "Eagle2x", "PS1 pixel corners filled in, colours kept."},
    {"hq2x", "HQ2x", "PS1 pixel edges rounded and blended."},
};
constexpr int kFilterCount = sizeof kFilters / sizeof kFilters[0];
std::string filter_get() {
    std::string v = "bilinear";
    vp_settings_string("display.filter", &v);
    return v == "linear" ? "bilinear" : v;
}
void filter_set(const std::string &v) { vp_settings_set_string("display.filter", v); }
int filter_match(const std::string &v) {
    for (int i = 0; i < kFilterCount; ++i) {
        if (v == kFilters[i].value) return i;
    }
    return -1;
}
const Select kFilterSelect = {"Texture Filtering", kFilters, kFilterCount, filter_get, filter_set, filter_match};
// Character Scaling: display.char_filter (lift/ps1_texture_filter_port.cpp tells characters' draws apart).
const Choice kCharFilters[] = {
    {"same", "Same as Texture Filtering", "Characters follow Texture Filtering (default)."},
    {"nearest", "Nearest", "Hard pixel edges."},
    {"bilinear", "Bilinear", "Smooth characters."},
    {"2xsai", "2xSaI", "Character pixels smoothed along their edges."},
    {"eagle2x", "Eagle2x", "Character pixel corners filled in, colours kept."},
    {"hq2x", "HQ2x", "Character pixel edges rounded and blended."},
};
constexpr int kCharFilterCount = sizeof kCharFilters / sizeof kCharFilters[0];
std::string char_filter_get() {
    std::string v = "same";
    vp_settings_string("display.char_filter", &v);
    return v == "linear" ? "bilinear" : v;
}
void char_filter_set(const std::string &v) { vp_settings_set_string("display.char_filter", v); }
int char_filter_match(const std::string &v) {
    for (int i = 0; i < kCharFilterCount; ++i) {
        if (v == kCharFilters[i].value) return i;
    }
    return -1;
}
const Select kCharFilterSelect = {"Character Scaling", kCharFilters, kCharFilterCount, char_filter_get, char_filter_set,
                                  char_filter_match};
const Select kResolutionSelect = {"Display Resolution", kResolutions, kResolutionCount, host_window_resolution_pref,
                                  host_window_set_resolution_pref, resolution_match};
const Select kAspectSelect = {"Aspect Ratio", kAspects, kAspectCount, host_window_aspect_pref,
                              host_window_set_aspect_pref, aspect_match};

const Page kCheatPages[] = {
    {"Battle Cheats",
     {{"cheats.infinite_hp", false, "Never Die", "Nobody in the party can fall in battle."},
      {"cheats.unlimited_hp_mp_exp", false, "Infinite DME, MP and EXP", "Unlimited stats for the party while in battle."},
      {"cheats.win_battle", true, "Instant Victory Button",
       "Press F9 or right analog (R3) for immediate victory.", win_get, win_set}},
     3},
    {"Multipliers",
     {{"cheats.materialize_modifier", false, "Materialize Points (MP) multiplier", "Chapter and field awards.", nullptr, nullptr, nullptr,
       true},
      {"cheats.exp_modifier", false, "Experience (EXP) multiplier", "EXP. earned in battle.", nullptr, nullptr, nullptr, true}},
     2},
    {"Unlocks",
     {{"cheats.unlock_all_characters", false, "All Einherjar", "Every einherjar joins. Saves keep your party."},
      {"cheats.unlock_all_abilities", false, "All Abilities", "Every skill at its top level. Saves keep yours."},
      {"cheats.unlock_all_items", false, "All Items", "99 of every item. Saves keep your inventory."},
      {"cheats.unlock_movie_gallery", false, "All Movies", "Unlock every movie in the Movie Gallery."},
      {"cheats.unlock_voice_gallery", false, "All Voice Lines", "Unlock every line in the Voice Collection."}},
     5},
    {"Extras", {}, 5, true},
};
const Page kVoicePages[] = {
    {"Display",
     {{"display.window_mode", false, "Fullscreen", "Fill the screen (F11 also switches).", fullscreen_get,
       fullscreen_set},
      {"display.resolution", false, "Display Resolution", "", nullptr, nullptr, &kResolutionSelect},
      {"display.aspect", false, "Aspect Ratio", "", nullptr, nullptr, &kAspectSelect},
      {"options.achievement_notice", true, "Achievement Notices", "Show a message at the bottom when one is unlocked."},
      {"input.fast_forward_toggle", true, "Fast-Forward Button", "Press F5 or left analog button (L3) to|toggle fast forward speed."}},
     5},
    {"Display",
     {{"display.char_filter", false, "Character Scaling", "", nullptr, nullptr, &kCharFilterSelect},
      {"display.filter", false, "Texture Filtering", "", nullptr, nullptr, &kFilterSelect},
      {"display.target_fps", false, "60 Frames per Second", "Smoother motion; the game keeps its speed.", fps60_get,
       fps60_set},
      {"display.vsync", true, "V-Sync", "Match frames to the display's refresh, without tearing."},
      {"options.face_display", true, "Show Portraits", "Show the speaker's portrait in message windows.", portraits_get,
       portraits_set}},
     5},
    {"Voices",
     {{"audio.undub", false, "Japanese Voices",
       "Use the original Japanese voice track instead|(not compatible with Generated Voices).", nullptr, undub_set},
      // Generated Voices is off the menu for now (it returns later); audio.generated_voices in vp-settings.ini still
      // sets it. To bring it back: restore this row and kGeneratedRow = 1 below.
      // {"audio.generated_voices", false, "Generated Voices", "Additional spoken voices for unvoiced lines.", nullptr,
      //  generated_set},
      {"audio.undubbed_voices", false, "Custom Voices", "Use your own voice files (custom-voices folder)."}},
     2},
};
constexpr int kVoicesPage = 2, kUndubRow = 0, kGeneratedRow = -1;  // -1: no Generated Voices row
enum { kMenuCheats, kMenuVoices, kMenuAchievements };
const Menu kMenus[] = {
    {"Cheats & Unlocks", kCheatPages, sizeof kCheatPages / sizeof kCheatPages[0]},
    {"Display & Voices", kVoicePages, sizeof kVoicePages / sizeof kVoicePages[0]},
    {"Achievements", nullptr, 0},  // pages made from the local achievements (achievement_page)
};

// Achievements (Options > Achievements): the 44 local achievements (lib_game_center_port.cpp), five a page, each row
// its label and when it was unlocked, its switch on when it is. Read-only: a switch moved goes back (keep_achievement_
// switches), and nothing is written.
constexpr int kAchievementsPerPage = 5;
int achievement_pages() { return (valkyrie_achievement_count() + kAchievementsPerPage - 1) / kAchievementsPerPage; }
// A row's achievement, from its key ("a<index>").
int achievement_of(const Row &r) { return r.key != nullptr && r.key[0] == 'a' ? std::atoi(r.key + 1) : -1; }
int g_menu = kMenuCheats;  // the menu shown (while g_dlc is set)
int g_page = 0;
// A choice's pages (while g_select is set): its values, a row each, in pages of up to five.
const Select *g_select = nullptr;
int g_select_page = 0;
int select_pages(const Select &c) { return (c.count + 4) / 5; }
int select_per_page(const Select &c) { return (c.count + select_pages(c) - 1) / select_pages(c); }
int select_first(const Select &c, int pg) { return pg * select_per_page(c); }
int select_rows(const Select &c, int pg) {
    const int n = c.count - select_first(c, pg);
    return n < select_per_page(c) ? n : select_per_page(c);
}
const Page &achievement_page() {
    static Page pg;
    static std::string title, keys[kAchievementsPerPage], labels[kAchievementsPerPage], texts[kAchievementsPerPage];
    // Built again only when the page or the count changes: the rows on screen hold these strings' pointers (a string
    // assigned again could free the buffer a row still shows).
    static int built_page = -1, built_count = -1;
    if (built_page == g_page && built_count == valkyrie_achievements_unlocked()) return pg;
    built_page = g_page;
    built_count = valkyrie_achievements_unlocked();
    title = "Achievements: " + std::to_string(valkyrie_achievements_unlocked()) + " of " +
            std::to_string(valkyrie_achievement_count());
    pg = Page{title.c_str(), {}, 0};
    for (int i = 0; i < kAchievementsPerPage; ++i) {
        const int a = g_page * kAchievementsPerPage + i;
        if (a >= valkyrie_achievement_count()) break;
        std::string date;
        const bool got = valkyrie_achievement_unlocked(a, &date);
        keys[i] = "a" + std::to_string(a);
        labels[i] = valkyrie_achievement_label(a);
        texts[i] = got ? (date.empty() ? std::string("Unlocked") : "Unlocked " + date) : std::string("Not yet unlocked");
        pg.rows[i] = Row{keys[i].c_str(), false, labels[i].c_str(), texts[i].c_str()};
        pg.count = i + 1;
    }
    return pg;
}
const Page &page() {
    if (g_select == nullptr && g_menu == kMenuAchievements) return achievement_page();
    if (g_select == nullptr) return kMenus[g_menu].pages[g_page];
    static Page choice_page;
    choice_page = Page{g_select->title, {}, select_rows(*g_select, g_select_page)};
    for (int i = 0; i < choice_page.count; ++i) {
        const Choice &c = g_select->choices[select_first(*g_select, g_select_page) + i];
        choice_page.rows[i] = Row{c.value, false, c.label, c.text};
    }
    return choice_page;
}
int page_count() {
    if (g_select != nullptr) return select_pages(*g_select);
    return g_menu == kMenuAchievements ? achievement_pages() : kMenus[g_menu].count;
}
int &page_index() { return g_select != nullptr ? g_select_page : g_page; }

// The label of a choice's current value.
std::string select_label(const Select &c) {
    const std::string v = c.get();
    const int i = c.match(v);
    return i >= 0 ? c.choices[i].label : v;
}

bool row_value(const Row &r) {
    if (g_select != nullptr) return g_select->match(g_select->get()) == g_select->match(r.key);  // a choice page
    if (r.select != nullptr) return false;
    if (g_menu == kMenuAchievements) return valkyrie_achievement_unlocked(achievement_of(r), nullptr);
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
                 int dx = 0, int dy = 0, bool drop_shadow = true, int font = 0) {
    const int idx = get<int>(btn, 0x30d0);
    if (idx < 0 || idx >= 0x80) return -1;
    unsigned char *slot = static_cast<unsigned char *>(btn) + 0x8d0 + idx * 0x50;
    std::memset(slot + 0x10, 0, 0x40);
    put<int>(slot, 0x10, dx);
    put<int>(slot, 0x14, dy);
    put<int>(slot, 0x18, font);  // font type: 0 the text font, 6 bold sans (fonts/texFontTable06)
    put<int>(slot, 0x1c, size);
    put<int>(slot, 0x20, size);
    slot[0x24] = drop_shadow ? 1 : 0;        // shadow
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
constexpr unsigned long kOptExit = 0x128;     // slot 7: Exit Game (title only)
constexpr unsigned long kOptAchievements = 0x108;  // slot 3: Achievements (the game's ShowAchievementList)

void *g_orig_init_title = nullptr;
void *g_orig_init_camp = nullptr, *g_orig_option_update = nullptr, *g_orig_option_dtor = nullptr;
void *g_camp_options = nullptr;   // the camp's CMenuOption while it exists
void *g_title_options = nullptr;  // the title's CMenuOption while it exists
int g_pending = -1;               // the menu the next CMenuDLC shows, or -1 (the game's own Extras)

bool released(const void *btn) {
    const auto *b = static_cast<const unsigned char *>(btn);
    return b != nullptr && b[6] != 0 && b[5] != 0 && b[0xc] != 0;  // StInfoSSAE::IsRelease
}

// A slight Gaussian blur on a label's glyphs, so our text is as soft as the game's label art: each glyph sprite
// (FLabel +0 vector<CHAR_DATA*>, CHAR_DATA +0x10 a cocos2d::Sprite on the font atlas) gets a 3x3 Gaussian shader,
// half blended with the sharp glyph.
// Glyph sprites are pooled, so a blurred one keeps its own GLProgramState here and gets it back when it is next
// given a glyph (valkyrie_glyph_unblur, from CHAR_DATA::init in lift/char_data_font_port.cpp).
std::unordered_map<void *, void *> g_blurred_glyphs;  // glyph sprite -> its own GLProgramState (retained)
constexpr float kBlurStep = 1.0f, kBlurMix = 0.5f;  // atlas texels between taps; share of the blur (subtle)

void *blur_program() {
    static void *program = nullptr;
    if (program != nullptr) return program;
    static const char kVert[] =
        "attribute vec4 a_position;\nattribute vec2 a_texCoord;\nattribute vec4 a_color;\n"
        "varying lowp vec4 v_fragmentColor;\nvarying highp vec2 v_texCoord;\n"
        "void main() {\n  gl_Position = CC_PMatrix * a_position;\n  v_fragmentColor = a_color;\n"
        "  v_texCoord = a_texCoord;\n}\n";
    char frag[1024];
    std::snprintf(frag, sizeof frag,
                  "varying lowp vec4 v_fragmentColor;\nvarying highp vec2 v_texCoord;\n"
                  "const highp vec2 kStep = vec2(%.6f, %.6f);\n"  // the font atlases are 2048 x 2048
                  "const lowp float kMix = %.3f;\n"
                  "void main() {\n"
                  "  highp vec2 u = v_texCoord;\n"
                  "  lowp vec4 s = texture2D(CC_Texture0, u);\n"
                  "  lowp vec4 c = s * 4.0;\n"
                  "  c += (texture2D(CC_Texture0, u + vec2(kStep.x, 0.0)) + texture2D(CC_Texture0, u - vec2(kStep.x, 0.0))\n"
                  "      + texture2D(CC_Texture0, u + vec2(0.0, kStep.y)) + texture2D(CC_Texture0, u - vec2(0.0, kStep.y))) * 2.0;\n"
                  "  c += texture2D(CC_Texture0, u + kStep) + texture2D(CC_Texture0, u - kStep)\n"
                  "      + texture2D(CC_Texture0, u + vec2(kStep.x, -kStep.y)) + texture2D(CC_Texture0, u + vec2(-kStep.x, kStep.y));\n"
                  "  gl_FragColor = v_fragmentColor * mix(s, c / 16.0, kMix);\n"
                  "}\n",
                  kBlurStep / 2048.0f, kBlurStep / 2048.0f, kBlurMix);
    // cocos2d::GLProgram::createWithByteArrays (autoreleased): kept for the run.
    program = reinterpret_cast<void *(*)(const char *, const char *)>(lift_resolve(0x76a148UL))(kVert, frag);
    if (program != nullptr) reinterpret_cast<void (*)(void *)>(lift_resolve(0x74f464UL))(program);  // Ref::retain
    else std::fprintf(stderr, "camp settings: label blur shader failed\n");
    return program;
}

void blur_label(void *btn, int idx) {
    if (idx < 0) return;
    void *program = blur_program();
    if (program == nullptr) return;
    auto *label = get<unsigned char *>(btn, 0x8d0 + idx * 0x50 + 8);
    if (label == nullptr) return;
    auto **begin = get<void **>(label, 0), **end = get<void **>(label, 8);
    for (void **it = begin; it != nullptr && it < end; ++it) {
        if (*it == nullptr) continue;
        void *sprite = get<void *>(*it, 0x10);
        if (sprite == nullptr || g_blurred_glyphs.count(sprite) != 0) continue;
        // cocos2d::Node::getGLProgramState() const, then setGLProgram(GLProgram*).
        void *state = reinterpret_cast<void *(*)(void *)>(lift_resolve(0x6ff61cUL))(sprite);
        if (state == nullptr) continue;
        reinterpret_cast<void (*)(void *)>(lift_resolve(0x74f464UL))(state);  // Ref::retain
        g_blurred_glyphs[sprite] = state;
        reinterpret_cast<void (*)(void *, void *)>(lift_resolve(0x6ff680UL))(sprite, program);
    }
}

// The label of one of our Options buttons, drawn to sit with the game's own label art.
void label_menu_button(void *btn, const char *text) {
    // The bold sans of fonts/texFontTable06 (the label art's typeface), at the art's letter height (29) and in its
    // colour (#3b3033, measured from Achievements), no shadow.
    const int idx =
        label_button(btn, "camp_btn_list_l02", "camp_txt_list_invo", text, 29, 0xff3b3033u, false, 0u, 1, 0, 0, false, 6);
    blur_label(btn, idx);
}

void show_button(void *btn, float x, float y, const char *text) {
    lift_fcall(kSetPos, btn, x, y);
    lift_fcall(kSetDisp, btn, 1);
    lift_fcall(kSetAutoButtonAnime, btn, 1, 0);
    static_cast<unsigned char *>(btn)[5] = 1;
    static_cast<unsigned char *>(btn)[6] = 1;
    lift_fcall(kSetPrio, btn, 10120);
    label_menu_button(btn, text);
}

// Camp > Options: slot 2 (the hidden bookstore / cloud button) right of Licenses opens Cheats & Unlocks; the Extras
// button (slot 4) is relabelled and opens Display & Voices. The game's Extras switches are a page of Cheats & Unlocks.
lift_x01 hook_init_camp(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_init_camp, a0, a1, a2, a3, a4, a5, a6, a7);
    void *self = reinterpret_cast<void *>(a0);
    void *ours = get<void *>(self, kOptBook);
    void *extras = get<void *>(self, kOptExtras);
    void *license = get<void *>(self, kOptLicense);
    if (ours == nullptr || extras == nullptr || license == nullptr) return r;
    show_button(ours, get<float>(extras, 0x3c), get<float>(license, 0x40), kMenus[kMenuCheats].label);
    label_menu_button(extras, kMenus[kMenuVoices].label);
    g_camp_options = self;
    if (g_trace) dump_parts("options button", ours);
    return r;
}

// Title > Options: the Extras slot (+0x110) and the Licenses slot (+0x120), both switched off there by InitTitle, are
// switched on in the free row below Achievements / Cloud Sync: Cheats & Unlocks left, Display & Voices right.
lift_x01 hook_init_title(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_init_title, a0, a1, a2, a3, a4, a5, a6, a7);
    void *self = reinterpret_cast<void *>(a0);
    void *extras = get<void *>(self, kOptExtras);
    void *license = get<void *>(self, kOptLicense);
    void *left = get<void *>(self, 0xf8);    // slot 1, Settings: the left column
    void *right = get<void *>(self, 0x100);  // slot 2, Cloud Sync: the right column
    if (extras == nullptr || license == nullptr || left == nullptr || right == nullptr) return r;
    const float y = get<float>(license, 0x40);
    show_button(extras, get<float>(left, 0x3c), y, kMenus[kMenuCheats].label);
    show_button(license, get<float>(right, 0x3c), y, kMenus[kMenuVoices].label);
    // Exit Game: slot 7, a hidden command-frame button the game leaves at the bottom centre, below the line.
    if (void *exit_btn = get<void *>(self, kOptExit); exit_btn != nullptr) {
        lift_fcall(kSetPos, exit_btn, 640.0f, 621.0f);
        lift_fcall(kSetDisp, exit_btn, 1);
        lift_fcall(kSetAutoButtonAnime, exit_btn, 1, 0);
        static_cast<unsigned char *>(exit_btn)[5] = 1;
        static_cast<unsigned char *>(exit_btn)[6] = 1;
        lift_fcall(kSetPrio, exit_btn, 10120);
        label_button(exit_btn, "btl_btn_cmd_frame", "camp_btn_txt_trans", "Exit Game", 28, 0xff3a3a3au, false, 0u, 1, 0,
                     0, false);  // no drop shadow
    }
    g_title_options = self;
    if (g_trace) dump_parts("title options button", extras);
    return r;
}

// One update in which the Extras slot holds `btn` (so the game builds the CMenuDLC for its release), for `menu`.
lift_x01 open_menu(void *self, unsigned long slot, int menu, LIFT_ARGS) {
    void *btn = get<void *>(self, slot);
    void *extras = get<void *>(self, kOptExtras);
    put(self, slot, extras);
    put(self, kOptExtras, btn);
    g_pending = menu;
    const lift_x01 r = call_orig(g_orig_option_update, a0, a1, a2, a3, a4, a5, a6, a7);
    put(self, kOptExtras, extras);
    put(self, slot, btn);
    g_pending = -1;
    if (g_trace) std::fprintf(stderr, "camp settings: %s pressed\n", kMenus[menu].label);
    return r;
}

lift_x01 hook_option_update(LIFT_ARGS) {
    void *self = reinterpret_cast<void *>(a0);
    if (self == g_title_options) {
        if (released(get<void *>(self, kOptExtras)))
            return open_menu(self, kOptExtras, kMenuCheats, a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
        if (released(get<void *>(self, kOptLicense)))
            return open_menu(self, kOptLicense, kMenuVoices, a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
        if (released(get<void *>(self, kOptAchievements)))
            return open_menu(self, kOptAchievements, kMenuAchievements, a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0,
                             0, 0);
        if (released(get<void *>(self, kOptExit))) {
            fine_lib_AndroidManager_appTerminate();  // the main loop stops after this frame and closes the window
            return call_orig(g_orig_option_update, a0, a1, a2, a3, a4, a5, a6, a7);
        }
    } else if (self == g_camp_options) {
        if (released(get<void *>(self, kOptBook)))
            return open_menu(self, kOptBook, kMenuCheats, a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
        if (released(get<void *>(self, kOptExtras)))
            return open_menu(self, kOptExtras, kMenuVoices, a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
        if (released(get<void *>(self, kOptAchievements)))
            return open_menu(self, kOptAchievements, kMenuAchievements, a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0,
                             0, 0);
    }
    return call_orig(g_orig_option_update, a0, a1, a2, a3, a4, a5, a6, a7);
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
constexpr uint32_t kTripleExp = 0x1;

void *g_orig_dlc_ctor = nullptr, *g_orig_dlc_dtor = nullptr, *g_orig_get_item_info = nullptr;
void *g_orig_is_cheat = nullptr, *g_orig_cheat_update = nullptr, *g_orig_mode_item = nullptr;
void *g_dlc = nullptr;  // the CMenuDLC in settings mode
bool g_values[5] = {};  // the current page's values as shown
const char *g_extras_text[5][3] = {};  // the Extras rows' texts as the constructor set them
int g_title_text = -1;  // the text slot of our title on the screen's title button

unsigned char *item_at(void *dlc, int i) { return static_cast<unsigned char *>(dlc) + kItems + i * kItemSize; }

void show_title(void *dlc) {
    void *title = get<void *>(dlc, kTopButtons + 8 * 2);
    if (title == nullptr) return;
    char text[64];
    std::snprintf(text, sizeof text, "%s  (%d/%d)", page().title, page_index() + 1, page_count());
    if (g_title_text < 0) {
        g_title_text = label_button(title, "root", "camp_title_sts", text, 36, 0xff3a3a44u, false,
                                    0xffffffffu, 0);  // dark grey, a light shadow (like the screens' title art)
    } else {
        CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(title),
                                      reinterpret_cast<const char *>(static_cast<long>(g_title_text)), "%s", text);
    }
}

void fill_page(void *dlc) {
    const Page &pg = page();
    if (pg.extras) {
        // The game's own rows (texts kept from the constructor) and flags (CVPDataBase::IsCheatEnable).
        void *db = *reinterpret_cast<void **>(&LIFT_DATA_AT(0xb23d48));  // CVPDataBase::s_pInstance
        for (int i = 0; i < 5; ++i) {
            unsigned char *item = item_at(dlc, i);
            const auto flag = static_cast<uint32_t>(lift_load(&LIFT_DATA_AT(kRowFlags + 4 * i), 0, 4));
            g_values[i] = db != nullptr && (call_orig(g_orig_is_cheat, reinterpret_cast<uint64_t>(db), flag).a & 1) != 0;
            put(item, 0x0, g_extras_text[i][0] ? g_extras_text[i][0] : "");
            put(item, 0x8, g_extras_text[i][1] ? g_extras_text[i][1] : "");
            put(item, 0x10, g_extras_text[i][2] ? g_extras_text[i][2] : "");
            put<int>(item, 0x18, flag == kTripleExp ? 0 : 1);  // replaced by the EXP multiplier
            put<int>(item, 0x1c, g_values[i] ? 1 : 0);
        }
        return;
    }
    for (int i = 0; i < 5; ++i) {
        unsigned char *item = item_at(dlc, i);
        if (i < pg.count) {
            g_values[i] = row_value(pg.rows[i]);
            put(item, 0x0, pg.rows[i].title);
            // A '|' splits the text: the rest goes in the board's third text. A choice shows its value.
            const char *bar = std::strchr(pg.rows[i].text, '|');
            static std::string parts[5][2];
            parts[i][0] = bar ? std::string(pg.rows[i].text, bar) : std::string(pg.rows[i].text);
            parts[i][1] = bar ? std::string(bar + 1) : std::string();
            if (pg.rows[i].select != nullptr) parts[i][0] = select_label(*pg.rows[i].select);
            if (pg.rows[i].slider) {
                parts[i][1] = parts[i][0];
                parts[i][0] = std::to_string(valkyrie_modifier(pg.rows[i].key)) + "x";
            }
            put(item, 0x8, parts[i][0].c_str());
            put(item, 0x10, parts[i][1].c_str());
            put<int>(item, 0x18, 1);
            put<int>(item, 0x1c, g_values[i] ? 1 : 0);
        } else {
            g_values[i] = false;
            put<int>(item, 0x18, 0);
            put<int>(item, 0x1c, 0);
        }
    }
}

// The rows' switches into vp-settings.ini, then applied (the Extras page: the game's own DLC flags).
void save_page(void *dlc) {
    const Page &pg = page();
    if (pg.extras) {
        bool changed = false;
        for (int i = 0; i < 5; ++i) changed |= (get<int>(item_at(dlc, i), 0x1c) != 0) != g_values[i];
        if (!changed) return;
        call_orig(g_orig_cheat_update, reinterpret_cast<uint64_t>(dlc));
        for (int i = 0; i < 5; ++i) g_values[i] = get<int>(item_at(dlc, i), 0x1c) != 0;
        std::fprintf(stderr, "camp settings: Extras switches updated\n");
        return;
    }
    if (g_select != nullptr) return;  // a choice applies when picked
    if (g_menu == kMenuAchievements) return;  // read-only
    bool changed = false;
    for (int i = 0; i < pg.count; ++i) {
        if (pg.rows[i].select != nullptr || pg.rows[i].slider) continue;
        const bool on = get<int>(item_at(dlc, i), 0x1c) != 0;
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

// The boards' switches from g_values.
void show_values(void *dlc) {
    for (int i = 0; i < 5; ++i) {
        if (void *board = get<void *>(dlc, kBoards + 8 * i)) static_cast<unsigned char *>(board)[0x84] = g_values[i] ? 1 : 0;
    }
}

// The Select buttons of the page's choice rows: the board's purchase button (+0x70) shown as a button, its switch
// (+0x68) hidden, as CDLCBoard::AdjustItemInfo does for a row not bought; labelled "Select" once per board.
constexpr unsigned long kBoardSwitch = 0x68, kBoardButton = 0x70;
constexpr unsigned long kDlcScroll = 0xb8;               // CMenuDLC: the boards' ScrollModule
constexpr unsigned long kAddScrollMaxVal = 0x3b4358UL;   // ScrollModule::addScrollMaxVal(int)
constexpr int kListPadding = 24;
const char *const kSelectAnchor = "btl_btn_cmd_frame";  // as on Next Page: the "Purchase" text art hidden
const char *const kSelectHide = "camp_btn_txt_trans";
void *g_select_labelled[5] = {};
void show_select_buttons(void *dlc) {
    const Page &pg = page();
    for (int i = 0; i < pg.count && g_select == nullptr; ++i) {
        if (pg.rows[i].select == nullptr) continue;
        void *board = get<void *>(dlc, kBoards + 8 * i);
        if (board == nullptr) continue;
        auto *button = get<unsigned char *>(board, kBoardButton);
        auto *sw = get<unsigned char *>(board, kBoardSwitch);
        if (button == nullptr || sw == nullptr) continue;
        put<uint16_t>(sw, 5, 0);
        lift_fcall(kSetDisp, sw, 0);
        lift_fcall(kSetAutoButtonAnime, button, 1, 0);
        put<uint16_t>(button, 5, 0x101);
        lift_fcall(kSetDisp, button, 1);
        if (g_select_labelled[i] != button) {
            g_select_labelled[i] = button;
            if (g_trace) dump_parts("select button", button);
            label_button(button, kSelectAnchor, kSelectHide, "Select", 26);
        }
    }
}

// ---- Slider rows -------------------------------------------------------------------------------------------------
// A bar made from the Settings screen's Voice vol. bar (entry 10 of CMenuOptionEnvPosTbl, GOT 0xac4570; SSBP 0), bound
// to the rows' list and placed beside the row's value every frame. As a volume bar, frame 100 - p shows p percent and a
// touch at u reads ((u - 0.5) * 1.2 + 0.5); 1x to 5x are 0 to 100 percent.
constexpr unsigned long kAutoBind = 0x2e56bcUL, kDestroySsae = 0x2e524cUL, kBindTouch = 0x2e5d64UL;
constexpr unsigned long kIsTouch = 0x2e8008UL, kIsTriggered = 0x2e806cUL, kSetGroup = 0x2e5930UL;
constexpr unsigned long kSetScale = 0x2e7658UL, kSetFrame = 0x2e7630UL;
constexpr std::size_t kTblEntry = 0x128;
constexpr float kBarWidthScale = 0.55f;
constexpr float kBarLeftOfSwitch = 190.0f, kBarBelowSwitch = 69.0f;  // design pixels from the row's switch
unsigned char *g_bars[5] = {};
void *g_bar_ssbp = nullptr;

bool slider_row(int i) {
    const Page &pg = page();
    return g_select == nullptr && !pg.extras && i < pg.count && pg.rows[i].slider;
}

void make_bars(void *dlc) {
    if (g_bars[0] != nullptr) return;
    void *manager = *reinterpret_cast<void **>(lift_load(&LIFT_DATA_AT(0xac35b8UL), 0, 8));
    const auto *table = reinterpret_cast<const unsigned char *>(lift_load(&LIFT_DATA_AT(0xac4570UL), 0, 8));
    if (manager == nullptr || table == nullptr) return;
    static unsigned char ours[6 * kTblEntry];
    const unsigned char *bar = nullptr, *end = nullptr;
    for (int n = 0; n < 0x20 && end == nullptr; ++n) {
        const unsigned char *e = table + n * kTblEntry;
        const int id = get<int>(e, 0);
        if (id == 10) bar = e;
        if (id == -1) end = e;
    }
    if (bar == nullptr || end == nullptr) return;
    for (int i = 0; i < 5; ++i) {
        std::memcpy(ours + i * kTblEntry, bar, kTblEntry);
        put<int>(ours + i * kTblEntry, 0, i);
    }
    std::memcpy(ours + 5 * kTblEntry, end, kTblEntry);
    g_bar_ssbp = reinterpret_cast<void *>(lift_fcall(0x2e3ee0UL, manager, 0));  // CSSBPManager::GetSSBP
    static unsigned long long option;
    option = static_cast<unsigned long long>(lift_load(&LIFT_DATA_AT(0x8dd438UL), 0, 8));
    lift_fcall(kAutoBind, g_bar_ssbp, ours, g_bars, 5, get<void *>(dlc, kDlcScroll), &option);
    for (unsigned char *b : g_bars) {
        if (b == nullptr) continue;
        lift_fcall(kSetGroup, b, get<int>(dlc, 0x60));
        const int half = static_cast<int>(350 * kBarWidthScale);  // the touch box does not follow the scale
        lift_fcall(kBindTouch, b, -half, -0x20, half, 0x20);
        using SetScale = void (*)(void *, float, float);
        reinterpret_cast<SetScale>(lift_resolve(kSetScale))(b, kBarWidthScale, 1.0f);
    }
}

void place_bars(void *dlc) {
    for (int i = 0; i < 5; ++i) {
        unsigned char *b = g_bars[i];
        void *board = get<void *>(dlc, kBoards + 8 * i);
        if (b == nullptr || board == nullptr || !slider_row(i)) continue;
        auto *sw = get<unsigned char *>(board, kBoardSwitch);
        if (sw == nullptr) continue;
        using SetPos = void (*)(void *, float, float);
        reinterpret_cast<SetPos>(lift_resolve(kSetPos))(b, get<float>(sw, 0x3c) - kBarLeftOfSwitch,
                                                        get<float>(sw, 0x40) + kBarBelowSwitch);
    }
}

// The page's bars shown at their values (their rows' switches hidden), the others' hidden and untouchable.
void show_sliders(void *dlc) {
    bool any = false;
    for (int i = 0; i < 5; ++i) any = any || slider_row(i);
    if (any) make_bars(dlc);
    for (int i = 0; i < 5; ++i) {
        unsigned char *b = g_bars[i];
        if (b == nullptr) continue;
        const bool on = slider_row(i);
        lift_fcall(kSetDisp, b, on ? 1 : 0);
        put<uint16_t>(b, 5, on ? 0x101 : 0);
        if (!on) continue;
        lift_fcall(kSetFrame, b, 100 - (valkyrie_modifier(page().rows[i].key) - 1) * 25);
        if (void *board = get<void *>(dlc, kBoards + 8 * i)) {
            if (auto *sw = get<unsigned char *>(board, kBoardSwitch)) {
                put<uint16_t>(sw, 5, 0);
                lift_fcall(kSetDisp, sw, 0);
            }
        }
    }
    place_bars(dlc);
}

void destroy_bars() {
    for (unsigned char *&b : g_bars) {
        if (b != nullptr && g_bar_ssbp != nullptr) lift_fcall(kDestroySsae, g_bar_ssbp, b);
        b = nullptr;
    }
}

void update_list(void *dlc);

void set_slider(void *dlc, int row, int value) {
    const Page &pg = page();
    value = std::clamp(value, 1, 5);
    if (value == valkyrie_modifier(pg.rows[row].key)) return;
    vp_settings_set_int(pg.rows[row].key, value);
    std::fprintf(stderr, "camp settings: %s = %d\n", pg.rows[row].key, value);
    static std::string shown[5];
    shown[row] = std::to_string(value) + "x";
    put(item_at(dlc, row), 0x8, shown[row].c_str());
    update_list(dlc);
}

// Every frame: the bars follow the list, and a finger or the mouse on one sets it.
void slider_frame(void *dlc) {
    place_bars(dlc);
    for (int i = 0; i < 5; ++i) {
        unsigned char *b = g_bars[i];
        if (b == nullptr || !slider_row(i)) continue;
        float at[4] = {};
        if (!(lift_fcall(kIsTouch, b, at) & 1) || !(lift_fcall(kIsTriggered, b) & 1)) continue;
        const float u = std::clamp((at[0] - 0.5f) * 1.2f + 0.5f, 0.0f, 1.0f);
        set_slider(dlc, i, 1 + static_cast<int>(u * 4.0f + 0.5f));
    }
}

// updateItemList, then the Select buttons. updateItemList lays out only the rows shown: the boards past them keep
// their last page's look, so they are hidden (AdjustItemInfo shows a board again when a page needs it).
void update_list(void *dlc) {
    lift_fcall(kUpdateItemList, dlc);
    for (int i = page().count; i < 5; ++i) {
        void *board = get<void *>(dlc, kBoards + 8 * i);
        if (board == nullptr) continue;
        for (unsigned long part : {0x68UL, 0x70UL, 0x78UL}) {
            auto *ssae = get<unsigned char *>(board, part);
            if (ssae == nullptr) continue;
            put<uint16_t>(ssae, 5, 0);
            lift_fcall(kSetDisp, ssae, 0);
        }
    }
    show_select_buttons(dlc);
    show_sliders(dlc);
    // Bottom padding: the list's scroll range ends with the last board flush against the clip (and a little cut);
    // ScrollModule::addScrollMaxVal (ELF 0x3b4358) adds to it only when the list scrolls at all.
    if (void *scroll = get<void *>(dlc, kDlcScroll)) lift_fcall(kAddScrollMaxVal, scroll, kListPadding);
}

// Keyboard / controller focus on a row's switch or Select button scrolls the rows' list: the first row to the top, the
// last to the bottom (so the whole row shows), the others in proportion. Applied at the next modeItem while no touch
// holds the list (ScrollModule +0xfe); pad_nav_port.cpp leaves these rows to us (valkyrie_settings_pages_reveal).
constexpr unsigned long kMoveFunc = 0x3b4c54UL;   // ScrollModule::moveFunc(float)
constexpr unsigned long kRegistPos = 0x3b4c20UL;  // ScrollModule::registPos()
int g_reveal_row = -1;

void apply_row_reveal(void *dlc) {
    if (g_reveal_row < 0) return;
    auto *scroll = static_cast<unsigned char *>(get<void *>(dlc, kDlcScroll));
    if (scroll == nullptr) {
        g_reveal_row = -1;
        return;
    }
    if (scroll[0xfe] != 0) return;
    const int n = page().count;
    const float max = get<float>(scroll, 0xe0);
    const float to = n > 1 && g_reveal_row < n ? max * static_cast<float>(g_reveal_row) / static_cast<float>(n - 1) : 0.0f;
    const float now = get<float>(scroll, 0xdc);
    g_reveal_row = -1;
    if (max <= 0 || to == now) return;
    lift_fcall(kMoveFunc, scroll, to - now);
    lift_fcall(kRegistPos, scroll);
}

// The choice row whose Select button `btn` is, on the page shown, or -1.
int select_row_of(const void *btn) {
    if (g_dlc == nullptr || g_select != nullptr || btn == nullptr) return -1;
    const Page &pg = page();
    for (int i = 0; i < pg.count; ++i) {
        if (pg.rows[i].select == nullptr) continue;
        void *board = get<void *>(g_dlc, kBoards + 8 * i);
        if (board != nullptr && get<void *>(board, kBoardButton) == btn) return i;
    }
    return -1;
}

lift_x01 hook_dlc_ctor(LIFT_ARGS) {
    if (g_pending >= 0) {
        g_dlc = reinterpret_cast<void *>(a0);
        g_reveal_row = -1;
        g_menu = g_pending;
        g_page = 0;
        g_select = nullptr;
        for (void *&b : g_select_labelled) b = nullptr;
        g_pending = -1;
    }
    const lift_x01 r = call_orig(g_orig_dlc_ctor, a0, a1, a2, a3, a4, a5, a6, a7);
    if (reinterpret_cast<void *>(a0) == g_dlc) {
        fill_page(g_dlc);
        show_values(g_dlc);
        update_list(g_dlc);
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
    if (reinterpret_cast<void *>(a0) == g_dlc) {
        destroy_bars();
        g_dlc = nullptr;
        g_reveal_row = -1;
        g_select = nullptr;
    }
    return r;
}

lift_x01 hook_get_item_info(LIFT_ARGS) {
    if (reinterpret_cast<void *>(a0) != g_dlc) return call_orig(g_orig_get_item_info, a0, a1, a2, a3, a4, a5, a6, a7);
    for (int i = 0; i < 5; ++i) {
        for (int k = 0; k < 3; ++k) g_extras_text[i][k] = get<const char *>(item_at(g_dlc, i), 8 * k);
    }
    // The screen makes a board only for each row shown now: all five, so a later page with more rows has its boards;
    // the constructor hook then lays out the real page.
    fill_page(g_dlc);
    for (int i = 0; i < 5; ++i) {
        unsigned char *item = item_at(g_dlc, i);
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
    if (g_dlc != nullptr && !page().extras) {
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

// On the Voices page Undub and Generated Voices exclude each other: switching one on switches the other off at once.
// A row's switch is its board's +0x84 (the item's +0x1c follows it); checked every frame from modeItem.
bool switch_on(void *dlc, int row) {
    void *board = get<void *>(dlc, kBoards + 8 * row);
    return board != nullptr && static_cast<unsigned char *>(board)[0x84] != 0;
}
void set_switch(void *dlc, int row, bool on) {
    if (void *board = get<void *>(dlc, kBoards + 8 * row)) static_cast<unsigned char *>(board)[0x84] = on ? 1 : 0;
    put<int>(item_at(dlc, row), 0x1c, on ? 1 : 0);
}
void exclusive_switches(void *dlc) {
    if (kGeneratedRow < 0) return;
    static bool was[2] = {};
    static const void *seen_dlc = nullptr;
    static int seen_page = -1;
    const bool voices = g_menu == kMenuVoices && g_page == kVoicesPage && g_select == nullptr;
    const bool now[2] = {voices && switch_on(dlc, kUndubRow), voices && switch_on(dlc, kGeneratedRow)};
    if (voices && seen_dlc == dlc && seen_page == g_page && now[0] && now[1]) {
        const int off = !was[0] ? kGeneratedRow : kUndubRow;  // the one switched on just now stays on
        set_switch(dlc, off, false);
        update_list(dlc);
        if (g_trace) std::fprintf(stderr, "camp settings: row %d switched off\n", off);
    }
    seen_dlc = dlc;
    seen_page = g_page;
    was[0] = voices && switch_on(dlc, kUndubRow);
    was[1] = voices && switch_on(dlc, kGeneratedRow);
}

int g_turn = 0;  // a page turn asked by PageUp / PageDown / L1 / R1 / L2 / R2, done in the next modeItem

// The page shown again, after a page turn or a choice opened or closed.
// The keys' / controller's cursor lets go of switches and bars the page shown no longer has: a held button stays in
// its list, and it would sit on the hidden one.
void forget_hidden_controls(void *dlc) {
    for (int i = 0; i < 5; ++i) {
        if (void *board = get<void *>(dlc, kBoards + 8 * i)) {
            auto *sw = get<unsigned char *>(board, kBoardSwitch);
            if (sw != nullptr && sw[5] == 0) pad_nav_forget(sw);
        }
        if (g_bars[i] != nullptr && !slider_row(i)) pad_nav_forget(g_bars[i]);
    }
}

void show_page(void *self) {
    fill_page(self);
    show_values(self);
    update_list(self);
    forget_hidden_controls(self);
    show_title(self);
}

void turn_page(void *self, int dir) {
    save_page(self);
    page_index() = (page_index() + dir + page_count()) % page_count();
    lift_fcall(kSoundPlay, 0);
    show_page(self);
    if (g_trace) std::fprintf(stderr, "camp settings: page %d (%s)\n", page_index(), page().title);
}

// Select pressed on choice row `row`: the choice's pages, from the one with the current value.
int g_select_pressed = -1;  // the row whose Select button was released (hook_is_release), or -1
bool g_cancel_pressed = false;  // Back or cancel while a choice is open (hook_is_release, hook_is_cancel)
void open_select(void *self, int row) {
    save_page(self);
    g_select = page().rows[row].select;
    const int cur = g_select->match(g_select->get());
    g_select_page = cur >= 0 ? cur / select_per_page(*g_select) : 0;
    lift_fcall(kSoundPlay, 0);
    show_page(self);
    if (g_trace) std::fprintf(stderr, "camp settings: choice %s opened\n", g_select->title);
}
void close_select(void *self) {
    if (g_trace) std::fprintf(stderr, "camp settings: choice %s closed\n", g_select->title);
    g_select = nullptr;
    show_page(self);
}
// On a choice page: a switch turned on picks its value (one turned off, the current one, keeps it); either closes.
bool pick_choice(void *self) {
    const Page &pg = page();
    for (int i = 0; i < pg.count; ++i) {
        if (switch_on(self, i) == g_values[i]) continue;
        const Choice &c = g_select->choices[select_first(*g_select, g_select_page) + i];
        if (switch_on(self, i)) {
            g_select->set(c.value);
            std::fprintf(stderr, "camp settings: %s = %s\n", g_select->title, c.value);
        }
        lift_fcall(kSoundPlay, 0);
        close_select(self);
        return true;
    }
    return false;
}

// Next Page acts as the game's IsTrigger says (lift/pad_nav_port.cpp): for a tap, on touch-down; for keyboard and
// controller navigation, only on confirm (focusing it presses it, to show the focus, but does not count). The game's
// own modeItem then must not see the press (it would open the shop): the button is inactive for that call.
// Achievements are read-only: a switch moved goes back to what the achievement is.
void keep_achievement_switches(void *dlc) {
    if (g_menu != kMenuAchievements || g_select != nullptr) return;
    bool moved = false;
    for (int i = 0; i < page().count; ++i) {
        if (switch_on(dlc, i) == g_values[i]) continue;
        set_switch(dlc, i, g_values[i]);
        moved = true;
    }
    if (moved) update_list(dlc);
}

lift_x01 hook_mode_item(LIFT_ARGS) {
    void *self = reinterpret_cast<void *>(a0);
    if (self == g_dlc) exclusive_switches(self);
    if (self == g_dlc) keep_achievement_switches(self);
    if (self == g_dlc) apply_row_reveal(self);
    if (self == g_dlc) slider_frame(self);
    if (self == g_dlc && g_turn != 0) {
        turn_page(self, g_turn);
        g_turn = 0;
    }
    if (self == g_dlc) {
        if (g_select != nullptr && g_cancel_pressed) {
            lift_fcall(kSoundPlay, 1);
            close_select(self);
        } else if (g_select != nullptr) {
            pick_choice(self);
        } else if (g_select_pressed >= 0 && g_select_pressed < page().count) {
            open_select(self, g_select_pressed);
        }
        g_select_pressed = -1;
        g_cancel_pressed = false;
    }
    auto *next = self == g_dlc ? static_cast<unsigned char *>(get<void *>(self, kTopButtons + 8 * 6)) : nullptr;
    if (next == nullptr || lift_fcall(kIsTrigger, next) == 0) {
        return call_orig(g_orig_mode_item, a0, a1, a2, a3, a4, a5, a6, a7);
    }
    turn_page(self, 1);
    const unsigned char active = next[6];
    next[6] = 0;
    const lift_x01 r = call_orig(g_orig_mode_item, a0, a1, a2, a3, a4, a5, a6, a7);
    next[6] = active;
    return r;
}

// StInfoSSAE::IsRelease (ELF 0x2e8094): a Select button's release opens its choice, unseen by the game (it would start
// a purchase); while a choice is open, Back's release returns to the page instead of closing the screen.
void *g_orig_is_release = nullptr, *g_orig_is_cancel = nullptr;
lift_x01 hook_is_release(LIFT_ARGS) {
    lift_x01 r = call_orig(g_orig_is_release, a0, a1, a2, a3, a4, a5, a6, a7);
    if (g_dlc == nullptr || (r.a & 1) == 0) return r;
    const void *btn = reinterpret_cast<void *>(a0);
    const int row = select_row_of(btn);
    if (row >= 0) {
        g_select_pressed = row;
        return lift_x01{0, r.b};
    }
    if (g_select != nullptr && btn == get<void *>(g_dlc, kTopButtons + 8 * 1)) {
        g_cancel_pressed = true;
        return lift_x01{0, r.b};
    }
    return r;
}
// StInfoSSAE::IsTrigger (ELF 0x2e8044), which modeItem asks of Back: likewise while a choice is open.
void *g_orig_is_trigger = nullptr;
lift_x01 hook_is_trigger(LIFT_ARGS) {
    lift_x01 r = call_orig(g_orig_is_trigger, a0, a1, a2, a3, a4, a5, a6, a7);
    if (g_dlc != nullptr && g_select != nullptr && (r.a & 1) != 0 &&
        reinterpret_cast<void *>(a0) == get<void *>(g_dlc, kTopButtons + 8 * 1)) {
        g_cancel_pressed = true;
        return lift_x01{0, r.b};
    }
    return r;
}
// CMenuManager::IsButtonCancel (ELF 0x327854): likewise while a choice is open.
lift_x01 hook_is_cancel(LIFT_ARGS) {
    lift_x01 r = call_orig(g_orig_is_cancel, a0, a1, a2, a3, a4, a5, a6, a7);
    if (g_dlc != nullptr && g_select != nullptr && (r.a & 1) != 0) {
        g_cancel_pressed = true;
        return lift_x01{0, r.b};
    }
    return r;
}

}  // namespace

// A glyph sprite is given a new glyph (lift/char_data_font_port.cpp): if blur_label blurred it, its own shader again.
void valkyrie_glyph_unblur(void *sprite) {
    auto it = g_blurred_glyphs.find(sprite);
    if (it == g_blurred_glyphs.end()) return;
    reinterpret_cast<void (*)(void *, void *)>(lift_resolve(0x6ff624UL))(sprite, it->second);  // setGLProgramState
    reinterpret_cast<void (*)(void *)>(lift_resolve(0x74f474UL))(it->second);                  // Ref::release
    g_blurred_glyphs.erase(it);
}

// For lift/settings_menu_port.cpp's navigation hooks: a slider row's bar is not touched by the cursor, and Left (dir
// 3) / Right (dir 4) move it.
namespace {

int slider_of(const void *ssae) {
    for (int i = 0; i < 5; ++i) {
        if (ssae != nullptr && ssae == g_bars[i]) return i;
    }
    return -1;
}

}  // namespace

// For lift/dlc_board_focus_port.cpp: the bar that stands in for this row's switch, or null.
unsigned char *valkyrie_slider_of_board(const void *board) {
    for (int i = 0; g_dlc != nullptr && i < 5; ++i) {
        if (slider_row(i) && get<void *>(g_dlc, kBoards + 8 * i) == board) return g_bars[i];
    }
    return nullptr;
}

bool valkyrie_slider_is(const void *ssae) { return g_dlc != nullptr && slider_of(ssae) >= 0; }

bool valkyrie_slider_adjust(const void *ssae, int dir) {
    const int row = g_dlc != nullptr ? slider_of(ssae) : -1;
    if (row < 0 || (dir != 3 && dir != 4) || !slider_row(row)) return false;
    static std::chrono::steady_clock::time_point last{};
    const auto now = std::chrono::steady_clock::now();
    if (now - last < std::chrono::milliseconds(150)) return true;  // a held key repeats slowly
    last = now;
    set_slider(g_dlc, row, valkyrie_modifier(page().rows[row].key) + (dir == 4 ? 1 : -1));
    lift_fcall(kSetFrame, g_bars[row], 100 - (valkyrie_modifier(page().rows[row].key) - 1) * 25);
    return true;
}

// For lift/save_pages_port.cpp: a text label on a button (see label_button).
int valkyrie_label_button(void *btn, const char *anchor, const char *hide, const char *text, int size,
                          unsigned colour, unsigned shadow) {
    return label_button(btn, anchor, hide, text, size, colour, false, shadow);
}

// For the pad navigation (lift/pad_nav_port.cpp): the settings pages' Next Page button.
bool camp_settings_nav_is_next_page(const void *ssae) {
    return g_dlc != nullptr && ssae != nullptr && ssae == get<void *>(g_dlc, kTopButtons + 8 * 6);
}

// Focus moved to ssae (lift/pad_nav_port.cpp): true when it is a row's switch or Select button on a settings page,
// whose list then scrolls as apply_row_reveal does.
bool valkyrie_settings_pages_reveal(const void *ssae) {
    if (g_dlc == nullptr || ssae == nullptr) return false;
    const int n = page().count;
    for (int i = 0; i < n && i < 5; ++i) {
        void *board = get<void *>(g_dlc, kBoards + 8 * i);
        if (board != nullptr && (get<void *>(board, kBoardSwitch) == ssae || get<void *>(board, kBoardButton) == ssae)) {
            g_reveal_row = i;
            return true;
        }
    }
    return false;
}

// PageUp / L1 / L2 (dir -1) and PageDown / R1 / R2 (+1) on a settings page (src/game_main.cpp): false when none is
// open (the key then does what it did).
bool valkyrie_settings_pages_turn(int dir) {
    if (g_dlc == nullptr) return false;
    g_turn = dir;
    return true;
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
    install(0x2e8094UL, &g_orig_is_release, reinterpret_cast<void *>(&hook_is_release));        // StInfoSSAE::IsRelease
    install(0x2e8044UL, &g_orig_is_trigger, reinterpret_cast<void *>(&hook_is_trigger));        // StInfoSSAE::IsTrigger
    install(0x327854UL, &g_orig_is_cancel, reinterpret_cast<void *>(&hook_is_cancel));          // CMenuManager::IsButtonCancel
    install(0x335bd8UL, &g_orig_get_item_info, reinterpret_cast<void *>(&hook_get_item_info));  // getItemInfo
    install(0x321e84UL, &g_orig_is_cheat, reinterpret_cast<void *>(&hook_is_cheat));            // IsCheatEnable
    install(0x3366d8UL, &g_orig_cheat_update, reinterpret_cast<void *>(&hook_cheat_update));    // SetCheatEnableUpdate
    install(0x336ddcUL, &g_orig_mode_item, reinterpret_cast<void *>(&hook_mode_item));          // CMenuDLC::modeItem
}

// For lift/settings_menu_port.cpp: label_button with every option, and hide_part.
int valkyrie_label_button_ex(void *btn, const char *anchor, const char *hide, const char *text, int size, unsigned colour,
                             bool edge, unsigned shadow, int align, int dx, int dy, bool drop_shadow) {
    return label_button(btn, anchor, hide, text, size, colour, edge, shadow, align, dx, dy, drop_shadow);
}
void valkyrie_hide_part(void *btn, const char *part) { hide_part(btn, part); }
// As valkyrie_label_button_ex, in a chosen font (6: the bold sans of the buttons' lettering).
int valkyrie_label_button_font(void *btn, const char *anchor, const char *hide, const char *text, int size,
                               unsigned colour, bool edge, unsigned shadow, int align, int dx, int dy, int font) {
    return label_button(btn, anchor, hide, text, size, colour, edge, shadow, align, dx, dy, false, font);
}
