#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include <zlib.h>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Extra save slots: ten pages of three manual saves on the Load and Save screens (CMemCardAccessBase and its
// CMenuLoad / CMenuSave). File 00 (Autosave) stays as it is; on page p (0-9) the File 1-3 tabs are save files 3p+1 to
// 3p+3, so page 1 is the game's own files 01-03 and existing saves stay where they were. The game itself only ever
// sees slots 0-3: the page is applied where save names become paths (valkyrie_save_name_remap, called from
// lift/save_path_port.cpp), so VP_SaveDataHead_02 on page 3 is the file VP_SaveDataHead_08.
//
// Two arrows (the camp's camp_btn_arw art) left of the tabs, PageUp / PageDown, L1 / L2 and R1 / R2 (src/game_main.cpp)
// turn the page; the screen then re-reads the save heads (updateMCData) and redraws the cards (updateSlotCards). The
// page of the last game saved or loaded is kept in vp_save_page.txt in the save folder: Continue on the title, and the
// next Load or Save screen, start on it. Leaving a screen goes back to that page.
//
// Save checks: VP_SYSTEMDATA keeps a CRC32 of each slot's head and main file (slots 0-3) and the game treats a slot
// whose file does not match as empty. A save on one page would so hide the same slot on the others; before the game
// reads the save heads (CVPDataBase::UpdateStorageSaveData) the CRCs of slots 1-3 are set from the shown page's files.
//
// Divergence: VP_SYSTEMDATA's other per-slot records (e.g. which slot holds a Seraphic Gate save) are indexed by slot
// 0-3, so they are shared by the pages.

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;
extern "C" void CSprSSBP_StInfoSSAE_SetString(long, const char *, ...);

std::string valkyrie_writable_dir();  // lift/save_path_port.cpp
std::string valkyrie_save_file_path(const char *name);  // lift/save_path_port.cpp (applies the page)
int valkyrie_label_button(void *btn, const char *anchor, const char *hide, const char *text, int size,
                          unsigned colour, unsigned shadow);  // lift/camp_settings_menu_port.cpp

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
        std::fprintf(stderr, "save pages: nothing registered at 0x%lx\n", vaddr);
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

const bool g_trace = std::getenv("VALKYRIE_TRACE_SAVEPAGES") != nullptr;

constexpr int kPages = 10;

// ---- The page ----------------------------------------------------------------------------------------------------

int g_page = -1;       // the page the save names are mapped to now (-1: not read yet)
int g_home_page = 0;   // the page of the last game saved or loaded (vp_save_page.txt)

std::string page_file() { return valkyrie_writable_dir() + "vp_save_page.txt"; }

void load_page() {
    if (g_page >= 0) return;
    g_page = 0;
    if (std::FILE *f = std::fopen(page_file().c_str(), "r")) {
        int p = 0;
        if (std::fscanf(f, "%d", &p) == 1 && p >= 1 && p <= kPages) g_page = p - 1;
        std::fclose(f);
    }
    g_home_page = g_page;
}

void set_home_page() {
    load_page();
    if (g_home_page == g_page) return;
    g_home_page = g_page;
    if (std::FILE *f = std::fopen(page_file().c_str(), "w")) {
        std::fprintf(f, "%d\n", g_page + 1);
        std::fclose(f);
    }
}

// The slot names of the Load / Save dialogs ("Load game from %s?"): char*[4] Autosave, File 1-3.
constexpr unsigned long kSlotNames = 0xac63f0UL;

void sync_slot_names() {
    static char names[3][16];
    static const char *orig[3] = {};
    for (int i = 0; i < 3; ++i) {
        const char **slot = reinterpret_cast<const char **>(&LIFT_DATA_AT(kSlotNames + 8 * (i + 1)));
        if (orig[i] == nullptr) orig[i] = *slot;
        if (g_page == 0) {
            *slot = orig[i];
        } else {
            std::snprintf(names[i], sizeof names[i], "File %d", g_page * 3 + i + 1);
            *slot = names[i];
        }
    }
}

// ---- The screens -------------------------------------------------------------------------------------------------

constexpr unsigned long kSSBPManager = 0xac35b8UL;  // GOT: &CSSBPManager::s_pInstance
constexpr unsigned long kGetSSBP = 0x2e3ee0UL;      // CSSBPManager::GetSSBP(int)
constexpr unsigned long kAutoBind = 0x2e56bcUL;     // CSprSSBP::AutoBindAnimationFromTbl(tbl, StInfoSSAE**, n, void*, opt*)
constexpr unsigned long kDestroySSAE = 0x2e524cUL;  // CSprSSBP::DestroySSAE(StInfoSSAE*)
constexpr unsigned long kAutoBindOption = 0x8dd438UL;
constexpr unsigned long kArrowEntry = 0xadf4d0UL;  // a StSSAETbl entry for camp_btn_arw (anims 01_l_wait .. 04_r_tap)
constexpr unsigned long kEntrySize = 0x128;
constexpr unsigned long kSetGroup = 0x2e5930UL;
constexpr unsigned long kSetPos = 0x2e5d8cUL;
constexpr unsigned long kSetDisp = 0x2e7670UL;
constexpr unsigned long kSetAutoButtonAnime = 0x2e7fccUL;
constexpr unsigned long kChangeAnime = 0x2e5dacUL;
constexpr unsigned long kSetPrio = 0x2e7644UL;
constexpr unsigned long kSetScale = 0x2e7658UL;
constexpr unsigned long kSetKeyLock = 0x2e7560UL;  // StInfoSSAE::SetKeyLock(bool, bool)
constexpr unsigned long kSetFrame = 0x2e7630UL;    // StInfoSSAE::SetFrame(int)
constexpr unsigned long kPlay = 0x2e74d0UL;        // StInfoSSAE::Play(bool)
constexpr unsigned long kSetPartVisible = 0x309664UL;  // ss::Player::setPartVisible(std::string const&, bool)
constexpr unsigned long kIsTrigger = 0x2e8044UL;
constexpr unsigned long kSoundPlay = 0x327878UL;
constexpr unsigned long kUpdateMCData = 0x341844UL;
constexpr unsigned long kUpdateSlotCards = 0x341c5cUL;
constexpr unsigned long kUpdateStorage = 0x323cacUL;  // CVPDataBase::UpdateStorageSaveData
constexpr unsigned long kDataBase = 0xb23d48UL;      // CVPDataBase::s_pInstance

// CMemCardAccessBase fields.
constexpr unsigned long kGroup = 0x60;       // int: the screen's sprite group
constexpr unsigned long kActiveSlot = 0x68;  // int: the selected tab (0 Autosave, 1-3 File 1-3)
constexpr unsigned long kButtons = 0xf8;     // StInfoSSAE*[10]: 0 back, 1 title, 2-5 tabs, 6 Load / Save
constexpr unsigned long kSSBPIndex = 0x170;  // int
constexpr unsigned long kSlotFlags = 0x70;   // u8[4]: the slot can be chosen (has a save, on the Load screens)
constexpr unsigned long kDialogs[] = {0x320, 0x328};  // CommonDialog*
constexpr unsigned long kSeqs[] = {0x334, 0x33c};     // int: the load / save sequence (0 idle)

// Design units; the tabs are centred on y 128, Autosave's left edge is at x 261.
constexpr float kArrowY = 128.0f, kLeftX = 112.0f, kRightX = 200.0f, kArrowScale = 0.64f;

struct Screen {
    void *self = nullptr;
    void *ssbp = nullptr;
    void *arrows[2] = {};
    int labels[3] = {-1, -1, -1};  // our text slot on each File tab
};
Screen g_screen;
int g_turn = 0;  // a page key's turn, done in the next Action
// Left / Right past the end of the tab row (pad navigation, save_pages_nav_edge): the turn's direction, so the new
// page's first (Right) or last (Left) tab that can be chosen is focused once it is turned.
int g_edge = 0;
const void *g_focus_next = nullptr;  // the tab for pad navigation to focus (save_pages_nav_default)
// An arrow showing its tap animation for a turn by key, and the Action updates left until it is put back.
int g_tap_arrow = -1;
int g_tap_left = 0;
// How the arrow looked before (the automatic button look: +0x38 animation, +0x98 frames played, +0x9c frame shown,
// +0xa0, +0xa3 reverse), put back after the tap.
struct ArrowLook {
    int32_t anim = 0, shown = 0;
    float played = 0;
    unsigned char a0 = 0, reverse = 0;
} g_tap_look;
constexpr unsigned long kSetAnimeInfo = 0x2e7398UL;  // StInfoSSAE::SetAnimeInfo(int)
constexpr int kTapUpdates = 10;

void *g_orig_load_ctor = nullptr, *g_orig_save_ctor = nullptr, *g_orig_continue_ctor = nullptr, *g_orig_dtor = nullptr, *g_orig_action = nullptr;
void *g_orig_save_data = nullptr;

void *ssbp_of(void *self) {
    void *mgr = **reinterpret_cast<void ***>(&LIFT_DATA_AT(kSSBPManager));
    if (mgr == nullptr) return nullptr;
    return reinterpret_cast<void *>(lift_fcall(kGetSSBP, mgr, get<int>(self, kSSBPIndex)));
}

void dump_parts(const char *what, const void *btn) {
    if (btn == nullptr) return;
    const int n = get<int>(btn, 0x4c8);
    std::fprintf(stderr, "save pages: %s %p parts:", what, btn);
    for (int k = 0; k < n && k < 64; ++k) {
        const char *name = get<const char *>(btn, 0x4d0 + 8 * k);
        std::fprintf(stderr, " %s", name != nullptr ? name : "-");
    }
    std::fprintf(stderr, " | pos %.0f,%.0f texts %d\n", get<float>(btn, 0x3c), get<float>(btn, 0x40),
                 get<int>(btn, 0x30d0));
}

void set_part_visible(void *btn, const char *part, bool on) {
    void *sprite = get<void *>(btn, 0x30);
    void *player = sprite != nullptr ? get<void *>(sprite, 0x48) : nullptr;
    if (player == nullptr) return;
    lift_string name;
    std::memset(&name, 0, sizeof name);
    lift_string_assign(&name, part, std::strlen(part));
    lift_fcall(kSetPartVisible, player, &name, on ? 1 : 0);
    if (name.lift_bytes[0] & 1) {
        void *heap = nullptr;
        std::memcpy(&heap, name.lift_bytes + 16, sizeof heap);
        std::free(heap);
    }
}

// The File tabs: our "File N" text in place of the game's label art (part camp_tab_txt_use), on every page so the
// tabs look alike (Autosave keeps its art).
void label_tabs(Screen &s) {
    sync_slot_names();
    for (int i = 0; i < 3; ++i) {
        void *tab = get<void *>(s.self, kButtons + 8 * (3 + i));
        if (tab == nullptr) continue;
        char text[16];
        std::snprintf(text, sizeof text, "File %d", g_page * 3 + i + 1);
        if (s.labels[i] < 0) {
            s.labels[i] = valkyrie_label_button(tab, "root", nullptr, text, 24, 0xff3a3a44u, 0xffffffffu);
        } else {
            CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(tab),
                                          reinterpret_cast<const char *>(static_cast<long>(s.labels[i])), "%s", text);
        }
        if (s.labels[i] >= 0) set_part_visible(tab, "camp_tab_txt_use", false);
    }
}

void bind_arrows(void *self) {
    g_screen = Screen{};
    g_screen.self = self;
    g_screen.ssbp = ssbp_of(self);
    if (g_trace) std::fprintf(stderr, "save pages: screen %p ssbp %p page %d\n", self, g_screen.ssbp, g_page + 1);
    if (g_screen.ssbp == nullptr) return;
    // A table of our own: the arrow entry twice (ids 0 and 1), then the terminator (id -1, no name).
    static unsigned char tbl[3 * kEntrySize];
    std::memcpy(tbl, &LIFT_DATA_AT(kArrowEntry), kEntrySize);
    std::memcpy(tbl + kEntrySize, &LIFT_DATA_AT(kArrowEntry), kEntrySize);
    std::memset(tbl + 2 * kEntrySize, 0, kEntrySize);
    put<int>(tbl, 0, 0);
    put<int>(tbl + kEntrySize, 0, 1);
    put<int>(tbl + 2 * kEntrySize, 0, -1);
    put<int>(tbl, 0x10, static_cast<int>(kLeftX));
    put<int>(tbl, 0x14, static_cast<int>(kArrowY));
    put<int>(tbl + kEntrySize, 0x10, static_cast<int>(kRightX));
    put<int>(tbl + kEntrySize, 0x14, static_cast<int>(kArrowY));
    uint64_t option = 0;
    std::memcpy(&option, &LIFT_DATA_AT(kAutoBindOption), sizeof option);
    lift_fcall(kAutoBind, g_screen.ssbp, tbl, g_screen.arrows, 2, 0, &option);
    for (int i = 0; i < 2; ++i) {
        void *a = g_screen.arrows[i];
        if (a == nullptr) continue;
        lift_fcall(kSetGroup, a, get<int>(self, kGroup));
        lift_fcall(kChangeAnime, a, i == 0 ? 0 : 2, 0);
        lift_fcall(kSetAutoButtonAnime, a, i == 0 ? 1 : 3, 0);
        lift_fcall(kSetPos, a, i == 0 ? kLeftX : kRightX, kArrowY);
        lift_fcall(kSetScale, a, kArrowScale, kArrowScale);
        lift_fcall(kSetDisp, a, 1);
        static_cast<unsigned char *>(a)[5] = 1;  // touch
        static_cast<unsigned char *>(a)[6] = 1;  // enabled
        lift_fcall(kSetPrio, a, 10120);
        if (g_trace) dump_parts(i == 0 ? "left arrow" : "right arrow", a);
    }
    if (g_trace) {
        for (int i = 0; i < 4; ++i) dump_parts("tab", get<void *>(self, kButtons + 8 * (2 + i)));
    }
    label_tabs(g_screen);
}

bool idle(void *self) {
    for (unsigned long off : kDialogs) {
        if (get<void *>(self, off) != nullptr) return false;
    }
    for (unsigned long off : kSeqs) {
        if (get<int>(self, off) != 0) return false;
    }
    return true;
}

// The tabs and the Load / Save button for the slot flags, as the screens' constructors set them up (they only do it
// once): a tab that can be chosen is a button, the selected one locked in its selected look; the others show their
// "none" look. The selection stays, or moves to the first slot that can be chosen (File 1-3, then Autosave).
void refresh_tabs(void *self) {
    const unsigned char *flags = static_cast<const unsigned char *>(self) + kSlotFlags;
    int active = get<int>(self, kActiveSlot);
    if (active < 0 || active > 3 || flags[active] == 0) {
        int pick = -1;
        for (int i : {1, 2, 3, 0}) {
            if (flags[i] != 0) {
                pick = i;
                break;
            }
        }
        if (pick >= 0) active = pick;
        put<int>(self, kActiveSlot, active);
    }
    bool any = false;
    for (int i = 0; i < 4; ++i) {
        void *tab = get<void *>(self, kButtons + 8 * (2 + i));
        if (tab == nullptr) continue;
        auto *b = static_cast<unsigned char *>(tab);
        if (flags[i] != 0) {
            any = true;
            lift_fcall(kSetAutoButtonAnime, tab, 1, 1);
            b[5] = 1;
            b[6] = 1;
            if (i == active) {
                lift_fcall(kSetKeyLock, tab, 1, 1);
            } else {
                lift_fcall(kSetKeyLock, tab, 0, 0);
                lift_fcall(kChangeAnime, tab, 0, 0);
            }
            lift_fcall(kSetFrame, tab, 10);
        } else {
            lift_fcall(kSetKeyLock, tab, 0, 0);
            b[0x1c] = 0;  // no automatic button look
            b[5] = 0;
            lift_fcall(kChangeAnime, tab, 3, 0);  // 04_none
            lift_fcall(kPlay, tab, 0);
        }
    }
    if (void *go = get<void *>(self, kButtons + 8 * 6)) {
        auto *b = static_cast<unsigned char *>(go);
        b[5] = any ? 1 : 0;
        b[6] = any ? 1 : 0;
        lift_fcall(kChangeAnime, go, any ? 0 : 2, 0);  // 01_wait / 03_none
        lift_fcall(kPlay, go, 0);
    }
}

void turn(void *self, int dir) {
    g_page = (g_page + dir + kPages) % kPages;
    if (g_trace) std::fprintf(stderr, "save pages: page %d\n", g_page + 1);
    lift_fcall(kSoundPlay, 2);
    lift_fcall(kUpdateMCData, self);
    lift_fcall(kUpdateSlotCards, self, -1);  // the slot flags of the new page
    refresh_tabs(self);
    lift_fcall(kUpdateSlotCards, self, get<int>(self, kActiveSlot));
    label_tabs(g_screen);
}

// ---- Save checks -------------------------------------------------------------------------------------------------

constexpr unsigned long kSystemSave = 0xac5e48UL;  // GOT: &CVPSystemData's StSaveData*
constexpr unsigned long kSlotCrcs = 268;          // StSaveData: u32 head CRC, u32 main CRC per slot 0-3

// CRC32 of a save file as the game checks it: of its decoded bytes (stored XOR 0x80; a head whose u16 at +8 is 0xd
// is not encoded, which the game also accepts as is). False when the file is missing.
bool file_crc(const char *name, bool head, uint32_t *out) {
    std::FILE *f = std::fopen(valkyrie_save_file_path(name).c_str(), "rb");
    if (f == nullptr) return false;
    std::vector<unsigned char> b;
    unsigned char buf[4096];
    for (std::size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) b.insert(b.end(), buf, buf + n);
    std::fclose(f);
    if (b.empty()) return false;
    const bool plain = head && b.size() > 9 && b[8] == 0x0d && b[9] == 0;
    if (!plain) {
        for (unsigned char &c : b) c ^= 0x80;
    }
    *out = static_cast<uint32_t>(crc32(0L, b.data(), static_cast<uInt>(b.size())));
    return true;
}

void sync_slot_crcs() {
    unsigned char **slot = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(kSystemSave));
    unsigned char *sys = slot != nullptr ? *slot : nullptr;
    if (sys == nullptr) return;
    for (int i = 1; i <= 3; ++i) {
        char head[32], main[32];
        std::snprintf(head, sizeof head, "VP_SaveDataHead_%02d", i);
        std::snprintf(main, sizeof main, "VP_SaveDataMain_%02d", i);
        uint32_t h = 0, m = 0;
        if (file_crc(head, true, &h) && file_crc(main, false, &m)) {
            put<uint32_t>(sys, kSlotCrcs + 8 * i, h);
            put<uint32_t>(sys, kSlotCrcs + 8 * i + 4, m);
        }
    }
}

void *g_orig_update_storage = nullptr;

lift_x01 hook_update_storage(LIFT_ARGS) {
    load_page();
    sync_slot_crcs();
    return call_orig(g_orig_update_storage, a0, a1, a2, a3, a4, a5, a6, a7);
}

lift_x01 hook_load_ctor(LIFT_ARGS) {
    load_page();
    g_page = g_home_page;
    const lift_x01 r = call_orig(g_orig_load_ctor, a0, a1, a2, a3, a4, a5, a6, a7);
    bind_arrows(reinterpret_cast<void *>(a0));
    return r;
}

lift_x01 hook_save_ctor(LIFT_ARGS) {
    load_page();
    g_page = g_home_page;
    const lift_x01 r = call_orig(g_orig_save_ctor, a0, a1, a2, a3, a4, a5, a6, a7);
    bind_arrows(reinterpret_cast<void *>(a0));
    return r;
}

// Continue on the title opens on Autosave when there is one. The game's constructor (CMenuContinue, ELF 0x344740)
// selects the file last used (CVPSystemData +0x24, at least File 1) and Autosave only when that file is empty; here the
// tabs then get the looks it gives them (selected: SetKeyLock(true, true); others: SetKeyLock(false, false) and
// ChangeAnime(0); both SetFrame(10)), the cards show Autosave (updateSlotCards(0)), and pad navigation focuses it.
void select_autosave(void *self) {
    const unsigned char *flags = static_cast<const unsigned char *>(self) + kSlotFlags;
    if (flags[0] == 0 || get<int>(self, kActiveSlot) == 0) return;
    for (int slot = 0; slot < 4; ++slot) {
        void *tab = get<void *>(self, kButtons + 8 * (2 + slot));
        if (tab == nullptr || flags[slot] == 0) continue;
        if (slot == 0) {
            lift_fcall(kSetKeyLock, tab, 1, 1);
        } else {
            lift_fcall(kSetKeyLock, tab, 0, 0);
            lift_fcall(kChangeAnime, tab, 0, 0);
        }
        lift_fcall(kSetFrame, tab, 10);
    }
    put<int>(self, kActiveSlot, 0);
    lift_fcall(kUpdateSlotCards, self, 0);
    g_focus_next = get<void *>(self, kButtons + 8 * 2);
}

lift_x01 hook_continue_ctor(LIFT_ARGS) {
    load_page();
    g_page = g_home_page;
    const lift_x01 r = call_orig(g_orig_continue_ctor, a0, a1, a2, a3, a4, a5, a6, a7);
    bind_arrows(reinterpret_cast<void *>(a0));
    select_autosave(reinterpret_cast<void *>(a0));
    return r;
}

lift_x01 hook_dtor(LIFT_ARGS) {
    void *self = reinterpret_cast<void *>(a0);
    if (g_screen.self == self) {
        for (void *a : g_screen.arrows) {
            if (a != nullptr && g_screen.ssbp != nullptr) lift_fcall(kDestroySSAE, g_screen.ssbp, a);
        }
        g_screen = Screen{};
        g_turn = 0;
        g_edge = 0;
        g_focus_next = nullptr;
        g_tap_arrow = -1;
    }
    const lift_x01 r = call_orig(g_orig_dtor, a0, a1, a2, a3, a4, a5, a6, a7);
    if (g_page != g_home_page) {
        g_page = g_home_page;
        sync_slot_names();
        if (void *db = *reinterpret_cast<void **>(&LIFT_DATA_AT(kDataBase))) lift_fcall(kUpdateStorage, db);
    }
    return r;
}

lift_x01 hook_action(LIFT_ARGS) {
    void *self = reinterpret_cast<void *>(a0);
    if (g_screen.self == self) {
        int dir = g_turn;
        const int edge = g_edge;
        g_turn = 0;
        g_edge = 0;
        bool touched = false;
        for (int i = 0; i < 2; ++i) {
            void *a = g_screen.arrows[i];
            if (a != nullptr && lift_fcall(kIsTrigger, a) != 0) {
                dir = i == 0 ? -1 : 1;
                touched = true;
            }
        }
        auto restore = [](int i) {
            auto *a = static_cast<unsigned char *>(g_screen.arrows[i]);
            if (a == nullptr) return;
            if (get<int32_t>(a, 0x38) != g_tap_look.anim) lift_fcall(kSetAnimeInfo, a, g_tap_look.anim);
            put<float>(a, 0x98, g_tap_look.played);
            put<int32_t>(a, 0x9c, g_tap_look.shown);
            a[0xa0] = g_tap_look.a0;
            a[0xa3] = g_tap_look.reverse;
        };
        if (g_tap_arrow >= 0 && --g_tap_left <= 0) {
            restore(g_tap_arrow);
            g_tap_arrow = -1;
        }
        if (dir != 0 && idle(self)) {
            turn(self, dir);
            // A turn by key or by Left / Right: the arrow shows the tap a touch would (01_l_wait 02_l_tap 03_r_wait 04_r_tap).
            const int i = dir < 0 ? 0 : 1;
            if (!touched && g_screen.arrows[i] != nullptr) {
                if (g_tap_arrow >= 0) restore(g_tap_arrow);
                const auto *a = static_cast<const unsigned char *>(g_screen.arrows[i]);
                g_tap_look = ArrowLook{get<int32_t>(a, 0x38), get<int32_t>(a, 0x9c), get<float>(a, 0x98), a[0xa0], a[0xa3]};
                lift_fcall(kChangeAnime, g_screen.arrows[i], i == 0 ? 1 : 3, 0);
                lift_fcall(kPlay, g_screen.arrows[i], 0);
                g_tap_arrow = i;
                g_tap_left = kTapUpdates;
            }
            if (edge != 0) {
                const unsigned char *flags = static_cast<const unsigned char *>(self) + kSlotFlags;
                g_focus_next = nullptr;
                for (int k = 0; k < 4; ++k) {
                    const int slot = edge > 0 ? k : 3 - k;
                    void *tab = get<void *>(self, kButtons + 8 * (2 + slot));
                    if (tab != nullptr && flags[slot] != 0) {
                        g_focus_next = tab;
                        break;
                    }
                }
            }
        }
        // loadSeq past the Yes (0x384 loading .. 0x3de; No goes to 0x3e7): File 1-3's page becomes the home page.
        const int st = get<int>(self, kSeqs[0]);
        const int slot = get<int>(self, kActiveSlot);
        if (st >= 0x384 && st < 0x3e7 && slot >= 1 && slot <= 3) set_home_page();
    }
    return call_orig(g_orig_action, a0, a1, a2, a3, a4, a5, a6, a7);
}

// CVPDataBase::SaveData(int slot, bool): a save to File 1-3 makes the shown page the home page.
lift_x01 hook_save_data(LIFT_ARGS) {
    const int slot = static_cast<int>(a1);
    if (slot >= 1 && slot <= 3) set_home_page();
    return call_orig(g_orig_save_data, a0, a1, a2, a3, a4, a5, a6, a7);
}

}  // namespace

// VP_SaveDataHead_NN / VP_SaveDataMain_NN with NN 1-3: the file of that slot on the current page.
std::string valkyrie_save_name_remap(const std::string &name) {
    load_page();
    if (g_page <= 0 || name.size() < 3 || name.compare(0, 11, "VP_SaveData") != 0) return name;
    const std::size_t n = name.size();
    if (name[n - 3] != '_' || name[n - 2] != '0' || name[n - 1] < '1' || name[n - 1] > '3') return name;
    char num[8];
    std::snprintf(num, sizeof num, "%02d", g_page * 3 + (name[n - 1] - '0'));
    return name.substr(0, n - 2) + num;
}

// PageUp / L1 / L2 (dir -1) and PageDown / R1 / R2 (+1) on the Load or Save screen (src/game_main.cpp): false when
// neither is open.
bool valkyrie_save_pages_turn(int dir) {
    if (g_screen.self == nullptr) return false;
    g_turn = dir;
    return true;
}

// Pad navigation (lift/pad_nav_port.cpp): the page arrows are not focused (the page keys and Left / Right past the
// tab row's ends turn the page).
bool save_pages_nav_is_arrow(const void *ssae) {
    return ssae != nullptr && g_screen.self != nullptr && (ssae == g_screen.arrows[0] || ssae == g_screen.arrows[1]);
}

// Left (dir 3) on the first tab that can be chosen, or Right (4) on the last one: the page turns and the new page's
// last / first such tab is focused (save_pages_nav_default). True when it turns.
bool save_pages_nav_edge(const void *ssae, int dir) {
    void *self = g_screen.self;
    if (self == nullptr || (dir != 3 && dir != 4) || !idle(self)) return false;
    int at = -1;
    for (int i = 0; i < 4; ++i) {
        if (get<void *>(self, kButtons + 8 * (2 + i)) == ssae) at = i;
    }
    const unsigned char *fl = static_cast<const unsigned char *>(self) + kSlotFlags;
    if (g_trace)
        std::fprintf(stderr, "save pages: edge %p dir %d at %d flags %d%d%d%d\n", ssae, dir, at, fl[0], fl[1], fl[2], fl[3]);
    if (at < 0) return false;
    const unsigned char *flags = static_cast<const unsigned char *>(self) + kSlotFlags;
    for (int i = dir == 4 ? at + 1 : at - 1; i >= 0 && i < 4; i += dir == 4 ? 1 : -1) {
        if (flags[i] != 0 && get<void *>(self, kButtons + 8 * (2 + i)) != nullptr) return false;  // not the end
    }
    g_turn = dir == 4 ? 1 : -1;
    g_edge = g_turn;
    return true;
}

// Confirm on the selected (green) tab: the screen's Load / Save button instead, which opens its Yes / No dialog
// ("Load game from Autosave?"). Null for any other button, or while the screen is busy.
const void *save_pages_nav_confirm_target(const void *ssae) {
    void *self = g_screen.self;
    if (self == nullptr || ssae == nullptr || !idle(self)) return nullptr;
    const int active = get<int>(self, kActiveSlot);
    if (active < 0 || active > 3 || get<void *>(self, kButtons + 8 * (2 + active)) != ssae) return nullptr;
    if (static_cast<const unsigned char *>(self)[kSlotFlags + active] == 0) return nullptr;
    return get<void *>(self, kButtons + 8 * 6);
}

const void *save_pages_nav_default() { return g_screen.self != nullptr ? g_focus_next : nullptr; }
void save_pages_nav_default_taken() { g_focus_next = nullptr; }

void valkyrie_save_pages_install() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    install(0x3438a8UL, &g_orig_load_ctor, reinterpret_cast<void *>(&hook_load_ctor));  // CMenuLoad::CMenuLoad
    install(0x343fd0UL, &g_orig_save_ctor, reinterpret_cast<void *>(&hook_save_ctor));  // CMenuSave::CMenuSave(bool)
    install(0x344740UL, &g_orig_continue_ctor, reinterpret_cast<void *>(&hook_continue_ctor));  // CMenuContinue
    install(0x3422e0UL, &g_orig_dtor, reinterpret_cast<void *>(&hook_dtor));            // CMemCardAccessBase::~
    install(0x342484UL, &g_orig_action, reinterpret_cast<void *>(&hook_action));        // CMemCardAccessBase::Action
    install(0x323cacUL, &g_orig_update_storage, reinterpret_cast<void *>(&hook_update_storage));  // UpdateStorage
    install(0x324168UL, &g_orig_save_data, reinterpret_cast<void *>(&hook_save_data));  // CVPDataBase::SaveData
}
