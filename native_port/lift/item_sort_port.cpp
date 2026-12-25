// Item sorting on Use Item, as the North American PlayStation release's: a sort button left of the Usable Items /
// Equipment / Artifacts tabs, Change Equip's order button with our label, steps through Type Order, Name Order
// and Newest First, each tap (or Start: Space, the controller's Start) the next, re-sorting all three tabs' lists.
// The order is kept in vp-settings.ini (menus.sort_items = type / name / newest); Type Order, the game's own, until
// one is picked. Change Equip's lists are left alone: the game sorts those itself, with that button.
//
// Orders: Type Order by item number (the game's data groups items by kind); Name Order by getItemName (ELF 0x35dc00);
// Newest First by inventory position, the last first (the inventory keeps items in the order first picked up).
// Ties keep the game's order.
//
// The game:
//  - CampDataBaseManager::getUseEquArtyItemDataItemCodeSet(use, equ, arty) (ELF 0x360d3c) lists the three tabs'
//    inventory positions (getItemID(position + 1), ELF 0x3629dc, gives the item) for CMenuCampItemUse (lists at +296 /
//    +320 / +344, the tab shown at +392); the hook sorts them as they are made, and ChangeScreen(tab, scroll_to_top)
//    (ELF 0x397c84) has the screen make them again after a change.
//  - CMenuCampItemUse (ctor ELF 0x397480, dtor 0x3986f0, Action 0x398944): its tabs (+136 / +144) place the button,
//    +228 is set while a dialog of its own is up (the button then steps aside).
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/src/vp_settings.h"

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;
int valkyrie_label_button_ex(void *btn, const char *anchor, const char *hide, const char *text, int size, unsigned colour,
                             bool edge, unsigned shadow, int align, int dx, int dy, bool drop_shadow);
void valkyrie_hide_part(void *btn, const char *part);  // lift/camp_settings_menu_port.cpp
int valkyrie_label_button_font(void *btn, const char *anchor, const char *hide, const char *text, int size,
                               unsigned colour, bool edge, unsigned shadow, int align, int dx, int dy, int font);
extern "C" void CSprSSBP_StInfoSSAE_SetString(long, const char *, ...);

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);
#define LIFT_ARGS                                                                                                  \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, double, \
        double, double, double, double, double, double, double

lift_x01 call(void *fn, uint64_t a0, uint64_t a1 = 0, uint64_t a2 = 0, uint64_t a3 = 0, uint64_t a4 = 0,
              uint64_t a5 = 0, uint64_t a6 = 0, uint64_t a7 = 0) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
}
lift_x01 call_at(unsigned long vaddr, uint64_t a0, uint64_t a1 = 0, uint64_t a2 = 0, uint64_t a3 = 0,
                 uint64_t a4 = 0) {
    return call(lift_resolve(vaddr), a0, a1, a2, a3, a4);
}

bool install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end()) {
        std::fprintf(stderr, "item sort: nothing registered at 0x%lx\n", vaddr);
        return false;
    }
    *orig = it->second;
    it->second = hook;
    return true;
}

enum Key { kType, kName, kNewest };
const char *const kKeyNames[] = {"Type Order", "Name Order", "Newest First"};  // short: they fit the button
const char *const kKeyIds[] = {"type", "name", "newest"};

struct Kind {
    const char *setting;
    std::vector<Key> keys;
    int mode = 0;  // index into keys
};
enum { kItems, kKinds };
Kind g_kinds[kKinds] = {
    {"menus.sort_items", {kType, kName, kNewest}},
};
bool g_trace = false;

void load_modes() {
    for (Kind &k : g_kinds) {
        std::string v;
        if (!vp_settings_string(k.setting, &v)) continue;
        for (std::size_t i = 0; i < k.keys.size(); ++i) {
            if (v == kKeyIds[k.keys[i]]) k.mode = static_cast<int>(i);
        }
    }
}

std::string name_of(uint64_t dbm, int id) {
    const auto *s = reinterpret_cast<const char *>(call_at(0x35dc00UL, dbm, static_cast<uint64_t>(id)).a);
    std::string n = s != nullptr ? s : "";
    for (char &c : n) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return n;
}

// Sorts a std::vector<int> (libc++: begin, end) of inventory positions.
void sort_list(uint64_t dbm, void *vec, int kind) {
    if (vec == nullptr) return;
    int **v = static_cast<int **>(vec);
    int *b = v[0], *e = v[1];
    if (b == nullptr || e - b < 2) return;
    const Key key = g_kinds[kind].keys[g_kinds[kind].mode];
    struct Entry {
        int value, order, num;
        std::string name;
    };
    std::vector<Entry> entries;
    for (int *p = b; p != e; ++p) {
        Entry en{*p, static_cast<int>(p - b), 0, {}};
        const int id = static_cast<int>(call_at(0x3629dcUL, dbm, static_cast<uint64_t>(*p + 1)).a);
        if (key == kName) en.name = name_of(dbm, id);
        else if (key == kType) en.num = id;
        else en.num = -*p;  // Newest: the last position first
        entries.push_back(std::move(en));
    }
    std::stable_sort(entries.begin(), entries.end(), [&](const Entry &x, const Entry &y) {
        if (key == kName) return x.name < y.name;
        return x.num < y.num;
    });
    for (std::size_t i = 0; i < entries.size(); ++i) b[i] = entries[i].value;
    if (g_trace) {
        std::fprintf(stderr, "item sort: %s by %s:", g_kinds[kind].setting, kKeyNames[key]);
        for (std::size_t i = 0; i < entries.size() && i < 12; ++i)
            std::fprintf(stderr, " %d(%d %s)", entries[i].value, entries[i].num, entries[i].name.c_str());
        std::fprintf(stderr, "\n");
    }
}

void *g_orig_item_lists = nullptr, *g_orig_use_ctor = nullptr;
unsigned char *g_use = nullptr;  // the open CMenuCampItemUse

lift_x01 hook_item_lists(LIFT_ARGS) {
    const lift_x01 r = call(g_orig_item_lists, a0, a1, a2, a3, a4, a5, a6, a7);
    for (uint64_t vec : {a1, a2, a3}) sort_list(a0, reinterpret_cast<void *>(vec), kItems);
    return r;
}

lift_x01 hook_use_ctor(LIFT_ARGS) {
    g_use = reinterpret_cast<unsigned char *>(a0);
    return call(g_orig_use_ctor, a0, a1, a2, a3, a4, a5, a6, a7);
}

template <typename T>
T field(const unsigned char *base, int off) {
    T v;
    std::memcpy(&v, base + off, sizeof v);
    return v;
}

// ---- The sort button (Use Item) -----------------------------------------------------------------------------------

constexpr unsigned long kCreateSsae = 0x2e5280UL;   // CSprSSBP::CreateSSAE(name, prio, parent) on an SSBP
constexpr unsigned long kAddAnime = 0x2e5940UL;     // StInfoSSAE::AddAnime(name, int)
constexpr unsigned long kChangeAnime = 0x2e5dacUL;  // StInfoSSAE::ChangeAnime(int, bool)
constexpr unsigned long kSetPos = 0x2e5d8cUL;       // StInfoSSAE::SetPos(float, float)
constexpr unsigned long kSetDisp = 0x2e7670UL;
constexpr unsigned long kBindTouch = 0x2e5d64UL;    // StInfoSSAE::BindTouch(l, t, r, b)
constexpr unsigned long kAutoAnime = 0x2e7fccUL;    // StInfoSSAE::SetAutoButtonAnime(int, bool)
constexpr unsigned long kIsRelease = 0x2e8094UL;
constexpr unsigned long kSetScale = 0x2e7658UL;     // StInfoSSAE::SetScale(float, float)
constexpr float kWiden = 1.25f;  // the art stretched for padding round our longer labels

void *g_orig_use_action = nullptr, *g_orig_use_dtor = nullptr;
void *g_button = nullptr;  // the sort button (kept for the run, on the game layer, shown on Use Item only)
int g_button_text = -1;    // its text slot
bool g_cycle = false;      // Start pressed: the next order at the screen's next update

void set_pos(void *b, float x, float y) {
    using F = void (*)(void *, float, float);
    reinterpret_cast<F>(lift_resolve(kSetPos))(b, x, y);
}

void show(bool on) {
    if (g_button != nullptr) lift_fcall(kSetDisp, g_button, on ? 1 : 0);
}

// The label is a child of the stretched art: scaled back across (FLabel::setScaleX, ELF 0x3ac76c, and the text
// slot's x scale at +0x3c for when it is laid out again) so its letters keep their shape.
void unstretch_label() {
    if (g_button_text < 0) return;
    unsigned char *slot = static_cast<unsigned char *>(g_button) + 0x8d0 + g_button_text * 0x50;
    const float sx = 1.0f / kWiden;
    std::memcpy(slot + 0x3c, &sx, sizeof sx);
    void *label = nullptr;
    std::memcpy(&label, slot + 8, sizeof label);
    if (label != nullptr) {
        using F = void (*)(void *, float);
        reinterpret_cast<F>(lift_resolve(0x3ac76cUL))(label, sx);
    }
}

const char *mode_name() {
    const Kind &k = g_kinds[kItems];
    return kKeyNames[k.keys[k.mode]];
}

// Change Equip's order button (UpdateEquButtonString, ELF 0x382b80: camp_btn_equ_sort_wpn01..03 / _arm01..02 / _get
// from the camp sprites, 01_wait / 02_tap, touch 216x50), its baked-in label (camp_btn_txt_trans) swapped for ours;
// its arrow (camp_equ_btn_arw) stays.
bool build(unsigned char *use) {
    if (g_button != nullptr) return true;
    unsigned char *res = field<unsigned char *>(use, 112);
    if (res == nullptr) return false;
    void *ssbp = field<void *>(res, 232);
    if (ssbp == nullptr) return false;
    // No parent, as Change Equip makes it: the game's layer, laid out (wide screens too) as the screen's own buttons.
    g_button = reinterpret_cast<void *>(lift_fcall(kCreateSsae, ssbp, "camp_btn_equ_sort_get", 0x2788, nullptr));
    if (g_button == nullptr) return false;
    lift_fcall(kAddAnime, g_button, "01_wait", 0);
    lift_fcall(kAddAnime, g_button, "02_tap", 0);
    lift_fcall(kChangeAnime, g_button, 0, 0);
    lift_fcall(kAutoAnime, g_button, 1, 0);
    lift_fcall(kBindTouch, g_button, static_cast<int>(-108 * kWiden), -25, static_cast<int>(108 * kWiden), 25);
    // Touch bound and the button active: key and controller navigation take it (lift/pad_nav_port.cpp).
    static_cast<unsigned char *>(g_button)[5] = 1;
    static_cast<unsigned char *>(g_button)[6] = 1;
    // The art's lettering: the buttons' bold sans, white with a grey outline, left of the arrow.
    g_button_text = valkyrie_label_button_font(g_button, "root", "camp_btn_txt_trans", mode_name(), 25, 0xffffffffu,
                                               true, 0xff5a5a6au, 1, -14, 0, 6);
    unstretch_label();
    return true;
}

// Left of the Usable Items tab, as far from it as the Equipment tab is on the other side.
void place(unsigned char *use) {
    unsigned char *usable = field<unsigned char *>(use, 136), *equ = field<unsigned char *>(use, 144);
    const float ux = field<float>(usable, 0x3c), uy = field<float>(usable, 0x40), ex = field<float>(equ, 0x3c);
    // Stretched, it keeps the gap to the Usable Items tab: its right end where the unstretched one's was.
    using F = void (*)(void *, float, float);
    reinterpret_cast<F>(lift_resolve(kSetScale))(g_button, kWiden, 1.0f);
    set_pos(g_button, ux - (ex - ux) - 108.0f * (kWiden - 1.0f), uy);
}

bool released(void *b) { return b != nullptr && (lift_fcall(kIsRelease, b) & 1) != 0; }

void next_order(unsigned char *use) {
    Kind &k = g_kinds[kItems];
    k.mode = (k.mode + 1) % static_cast<int>(k.keys.size());
    vp_settings_set_string(k.setting, kKeyIds[k.keys[k.mode]]);
    if (g_button_text >= 0)
        CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(g_button),
                                      reinterpret_cast<const char *>(static_cast<long>(g_button_text)), "%s", mode_name());
    unstretch_label();
    call_at(0x397c84UL, reinterpret_cast<uint64_t>(use), static_cast<uint64_t>(field<int32_t>(use, 392)), 0);
    if (g_trace) std::fprintf(stderr, "item sort: %s\n", mode_name());
}

lift_x01 hook_use_action(LIFT_ARGS) {
    unsigned char *use = reinterpret_cast<unsigned char *>(a0);
    if (!build(use)) return call(g_orig_use_action, a0, a1, a2, a3, a4, a5, a6, a7);
    place(use);
    // A dialog of the screen's own (use an item? which character?) is up: the button steps aside.
    const bool own_dialog = field<uint8_t>(use, 228) != 0;
    show(!own_dialog);
    const bool cycle = g_cycle || released(g_button);
    g_cycle = false;
    if (cycle && !own_dialog) next_order(use);
    return call(g_orig_use_action, a0, a1, a2, a3, a4, a5, a6, a7);
}

lift_x01 hook_use_dtor(LIFT_ARGS) {
    if (reinterpret_cast<unsigned char *>(a0) == g_use) {
        g_use = nullptr;
        g_cycle = false;
        show(false);
    }
    return call(g_orig_use_dtor, a0, a1, a2, a3, a4, a5, a6, a7);
}

}  // namespace

void valkyrie_item_sort_install() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    g_trace = std::getenv("VALKYRIE_TRACE_SORT") != nullptr;
    load_modes();
    install(0x360d3cUL, &g_orig_item_lists, reinterpret_cast<void *>(&hook_item_lists));  // getUseEquArtyItemData...
    install(0x397480UL, &g_orig_use_ctor, reinterpret_cast<void *>(&hook_use_ctor));  // CMenuCampItemUse
    install(0x398944UL, &g_orig_use_action, reinterpret_cast<void *>(&hook_use_action));  // CMenuCampItemUse::Action
    install(0x3986f0UL, &g_orig_use_dtor, reinterpret_cast<void *>(&hook_use_dtor));
}

// Start (src/game_main.cpp): on Use Item, the next order. False when that screen is not open.
bool valkyrie_item_sort_cycle() {
    if (g_use == nullptr || g_button == nullptr) return false;
    g_cycle = true;
    return true;
}
