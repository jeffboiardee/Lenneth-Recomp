// Unlock-all cheats (vp-settings.json cheats.unlock_all_characters / unlock_all_abilities / unlock_all_items).
//
// Game data (the PS1 game's copies; the Android side keeps mirrors with the same layouts):
//  - Party: CCommonMemory (GOT 0xac1c60 -> pointer) +104 -> PARTYDATA[25] (0xec bytes, character id = index + 1).
//    +0xd9 roster state: 0 not joined, 1 in reserve, 2 in the battle party (Camp::CampPartyInit lists the 1s);
//    +0x9c class mask; +0x66 + s skill level, s = 0..46 (CampDataBaseManager::setCharaInfoSkillLv). A new game sets up
//    all 25 records from PartyInitData (Title::SetupPartyData, ELF 0x5ec52c) with +0xd9 = 0: joining only changes the
//    roster state (Field::SceSetParty, the event script's party command).
//  - Work area S: CCommonMemory +24. Battle slots +0x5c8..+0x5cb (character ids); inventory: item ids u16[612] at
//    +0x5f2, counts u8[612] at +0xaba, the 15 "new item" ids at +0x516 (SetItem(id, delta, max, mark_new), ELF
//    0x3fe3b4, maintains all three).
//  - Skills: SkillFixData (0xadda4c, 47 records of 11 bytes: CP per level x8, class mask, category, max level).
//    A skill can be learnt when its class mask meets the character's and its bit is set in the "skills available"
//    bits at (CVPDataBase +0x40) + 0x101 (CampDataBaseManager::getStudyAndStudyAbleSkillNum, ELF 0x3641e0).
//  - Android mirrors: CVPDataBase (0xb23d48) +0x30 -> PARTYDATA[25] (same layout), +0x28 -> SAVEDATA, whose
//    inventory sits 0x478 bytes before the work area's (+0x17a ids, +0x642 counts).
//
// The cheats change memory only. A genuine copy (what the player really has) is kept beside it and swapped in
// around every save (CVPDataBase::SaveData / AutoSave / UpdateStorageSaveData), so saves hold only what was really
// unlocked: with the cheat set back to false, the next start shows the player's own characters, skills and items.
// Real changes while a cheat is on reach the genuine copy too: SetItem runs on both copies, the event script's
// party commands run on the genuine roster (a character recruited in the story stays recruited), and the roster
// states the camp sets are followed. A load or a new game (Camp::CardLoadFinish, Field::LastDataLoad,
// Title::FieldLoad) takes the genuine copy afresh and applies the cheats again. Not covered: skill levels the
// player raises while unlock_all_abilities is on are not saved (they are at their maximum already), and spells are
// not unlocked (a sorcerer holds at most 10 of the 24).
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/src/vp_settings.h"

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);

constexpr int kPartyCount = 25;
constexpr int kPartySize = 0xec;
constexpr int kRoster = 0xd9;
constexpr int kClassMask = 0x9c;
constexpr int kSkillLevel = 0x66;
constexpr int kSkillCount = 47;
constexpr int kItemCount = 612;
constexpr int kItemIds = 0x5f2;
constexpr int kItemCounts = 0xaba;
constexpr int kNewItems = 0x516;  // u16[15]
constexpr int kNewItemsBytes = 30;
constexpr int kSlots = 0x5c8;
constexpr int kAndroidItemShift = 0x478;  // SAVEDATA inventory = work area inventory - 0x478
constexpr int kSkillBits = 0x101;
constexpr int kSkillBitsBytes = 6;
constexpr int kItemMax = 99;

unsigned char *deref_got(unsigned long got) {
    auto *slot = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(got));
    return slot != nullptr ? *reinterpret_cast<unsigned char **>(slot) : nullptr;
}
unsigned char *ptr_at(unsigned char *base, int off) {
    unsigned char *p = nullptr;
    if (base != nullptr) std::memcpy(&p, base + off, 8);
    return p;
}
unsigned char *common_memory() { return deref_got(0xac1c60); }
unsigned char *ps1_party() { return ptr_at(common_memory(), 104); }
unsigned char *work() { return ptr_at(common_memory(), 24); }
unsigned char *database() { return *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xb23d48)); }
unsigned char *android_party() { return ptr_at(database(), 0x30); }
unsigned char *android_save() { return ptr_at(database(), 0x28); }
unsigned char *skill_bits() {
    unsigned char *p = ptr_at(database(), 0x40);
    return p != nullptr ? p + kSkillBits : nullptr;
}
const unsigned char *skill_fix() { return reinterpret_cast<const unsigned char *>(&LIFT_DATA_AT(0xadda4c)); }

// Item ids that exist: a name in g_pItemInitData (GOT 0xac3080 -> 612 records of 32 bytes, name pointer first).
bool item_exists(int id) {
    auto *table = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac3080));
    if (table == nullptr) return false;
    const char *name = nullptr;
    std::memcpy(&name, table + 32 * (id - 1), 8);
    return name != nullptr && name[0] != '\0';
}

bool setting(const char *path) {
    bool on = false;
    vp_settings_bool(path, &on);
    return on;
}
struct Flags {
    bool chars = setting("cheats.unlock_all_characters");
    bool skills = setting("cheats.unlock_all_abilities");
    bool items = setting("cheats.unlock_all_items");
    bool any() const { return chars || skills || items; }
};
// Read at the first frame, and again when the camp settings page changes a switch (valkyrie_unlock_cheats_refresh).
Flags g_flags{false, false, false};  // read at the first frame, not during static initialisation
const Flags &flags() { return g_flags; }

// ---- The genuine copy --------------------------------------------------------------------------------------------

struct Genuine {
    bool valid = false;
    unsigned char roster[kPartyCount] = {};
    bool added[kPartyCount] = {};  // put in the reserve by the cheat
    unsigned char skills[kPartyCount][kSkillCount] = {};
    unsigned char bits[kSkillBitsBytes] = {};
    unsigned char item_ids[kItemCount * 2] = {};
    unsigned char item_counts[kItemCount] = {};
    unsigned char new_items[kNewItemsBytes] = {};
};
Genuine g;
unsigned char g_applied_roster[kPartyCount] = {};  // the roster as the cheat last left it

bool data_ready() { return ps1_party() != nullptr && work() != nullptr; }

void read_items(unsigned char *ids, unsigned char *counts, unsigned char *fresh) {
    unsigned char *s = work();
    std::memcpy(ids, s + kItemIds, kItemCount * 2);
    std::memcpy(counts, s + kItemCounts, kItemCount);
    std::memcpy(fresh, s + kNewItems, kNewItemsBytes);
}
void write_items(const unsigned char *ids, const unsigned char *counts, const unsigned char *fresh) {
    unsigned char *s = work();
    std::memcpy(s + kItemIds, ids, kItemCount * 2);
    std::memcpy(s + kItemCounts, counts, kItemCount);
    std::memcpy(s + kNewItems, fresh, kNewItemsBytes);
    if (unsigned char *a = android_save()) {
        std::memcpy(a + kItemIds - kAndroidItemShift, ids, kItemCount * 2);
        std::memcpy(a + kItemCounts - kAndroidItemShift, counts, kItemCount);
    }
}

void read_skills(unsigned char (*skills)[kSkillCount], unsigned char *bits) {
    unsigned char *p = ps1_party();
    for (int c = 0; c < kPartyCount; ++c) std::memcpy(skills[c], p + c * kPartySize + kSkillLevel, kSkillCount);
    if (unsigned char *b = skill_bits()) std::memcpy(bits, b, kSkillBitsBytes);
}
void write_skills(const unsigned char (*skills)[kSkillCount], const unsigned char *bits) {
    for (unsigned char *p : {ps1_party(), android_party()}) {
        if (p == nullptr) continue;
        for (int c = 0; c < kPartyCount; ++c) std::memcpy(p + c * kPartySize + kSkillLevel, skills[c], kSkillCount);
    }
    if (unsigned char *b = skill_bits()) std::memcpy(b, bits, kSkillBitsBytes);
}

void write_roster(int c, unsigned char v) {
    for (unsigned char *p : {ps1_party(), android_party()}) {
        if (p != nullptr) p[c * kPartySize + kRoster] = v;
    }
}

// Takes what is in memory as genuine (after a load or a new game).
void take_genuine() {
    unsigned char *p = ps1_party();
    for (int c = 0; c < kPartyCount; ++c) {
        g.roster[c] = p[c * kPartySize + kRoster];
        g.added[c] = false;
    }
    read_skills(g.skills, g.bits);
    read_items(g.item_ids, g.item_counts, g.new_items);
    g.valid = true;
}

// ---- Applying the cheats -----------------------------------------------------------------------------------------

lift_x01 call_orig(void *fn, uint64_t a0, uint64_t a1 = 0, uint64_t a2 = 0, uint64_t a3 = 0, uint64_t a4 = 0,
                   uint64_t a5 = 0, uint64_t a6 = 0, uint64_t a7 = 0) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
}
void *g_orig_set_item = nullptr;

void apply_characters() {
    unsigned char *p = ps1_party();
    for (int c = 0; c < kPartyCount; ++c) {
        if (p[c * kPartySize + kRoster] == 0 && p[c * kPartySize + kClassMask] != 0) {
            write_roster(c, 1);
            g.added[c] = true;
        }
    }
}

void apply_skills() {
    const unsigned char *fix = skill_fix();
    for (unsigned char *p : {ps1_party(), android_party()}) {
        if (p == nullptr) continue;
        for (int c = 0; c < kPartyCount; ++c) {
            unsigned char *rec = p + c * kPartySize;
            for (int s = 0; s < kSkillCount; ++s) {
                const unsigned char mask = fix[s * 11 + 8], max = fix[s * 11 + 10];
                if ((mask & rec[kClassMask]) != 0 && rec[kSkillLevel + s] < max) rec[kSkillLevel + s] = max;
            }
        }
    }
    if (unsigned char *b = skill_bits()) {
        for (int s = 0; s < kSkillCount; ++s) b[s >> 3] |= static_cast<unsigned char>(1u << (s & 7));
    }
}

void apply_items() {
    if (g_orig_set_item == nullptr) return;
    unsigned char *s = work();
    for (int id = 1; id <= kItemCount; ++id) {
        if (!item_exists(id)) continue;
        int have = 0;
        for (int k = 0; k < kItemCount; ++k) {
            std::uint16_t v;
            std::memcpy(&v, s + kItemIds + 2 * k, 2);
            if (v == id) {
                have = s[kItemCounts + k];
                break;
            }
        }
        if (have < kItemMax) call_orig(g_orig_set_item, id, kItemMax - have, kItemMax, 0);
    }
    unsigned char ids[kItemCount * 2], counts[kItemCount], fresh[kNewItemsBytes];
    read_items(ids, counts, fresh);
    write_items(ids, counts, g.new_items);  // the "new" marks stay the player's own
}

void apply_all() {
    if (flags().chars) apply_characters();
    if (flags().skills) apply_skills();
    if (flags().items) apply_items();
    unsigned char *p = ps1_party();
    for (int c = 0; c < kPartyCount; ++c) g_applied_roster[c] = p[c * kPartySize + kRoster];
}

// ---- Swapping the genuine copy in and out ------------------------------------------------------------------------

struct Cheated {  // memory as the cheats left it, to put back after a save
    unsigned char roster[kPartyCount];
    unsigned char slots[4];
    unsigned char skills[kPartyCount][kSkillCount];
    unsigned char bits[kSkillBitsBytes];
    unsigned char item_ids[kItemCount * 2];
    unsigned char item_counts[kItemCount];
    unsigned char new_items[kNewItemsBytes];
};

void read_cheated(Cheated *m) {
    unsigned char *p = ps1_party();
    for (int c = 0; c < kPartyCount; ++c) m->roster[c] = p[c * kPartySize + kRoster];
    std::memcpy(m->slots, work() + kSlots, 4);
    read_skills(m->skills, m->bits);
    read_items(m->item_ids, m->item_counts, m->new_items);
}

void put_genuine_roster() {
    unsigned char *s = work();
    for (int c = 0; c < kPartyCount; ++c) {
        if (!g.added[c]) continue;
        write_roster(c, 0);
        for (int k = 0; k < 4; ++k) {
            if (s[kSlots + k] == c + 1) s[kSlots + k] = 0;  // out of the battle party too
        }
    }
}

void put_genuine() {
    if (flags().chars) put_genuine_roster();
    if (flags().skills) write_skills(g.skills, g.bits);
    if (flags().items) write_items(g.item_ids, g.item_counts, g.new_items);
}

void put_cheated(const Cheated &m) {
    if (flags().chars) {
        for (int c = 0; c < kPartyCount; ++c) write_roster(c, m.roster[c]);
        std::memcpy(work() + kSlots, m.slots, 4);
    }
    if (flags().skills) write_skills(m.skills, m.bits);
    if (flags().items) write_items(m.item_ids, m.item_counts, m.new_items);
}

int g_depth = 0;  // nested saves (SaveData calls UpdateStorageSaveData) swap once

// Runs a save with the genuine copy in memory, then puts the cheated memory back as it was.
lift_x01 with_genuine_save(void *orig, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                           uint64_t a6, uint64_t a7, const char *what) {
    if (!g.valid || !flags().any() || g_depth > 0 || !data_ready()) {
        ++g_depth;
        const lift_x01 r = call_orig(orig, a0, a1, a2, a3, a4, a5, a6, a7);
        --g_depth;
        return r;
    }
    static Cheated m;
    read_cheated(&m);
    put_genuine();
    ++g_depth;
    const lift_x01 r = call_orig(orig, a0, a1, a2, a3, a4, a5, a6, a7);
    --g_depth;
    put_cheated(m);
    static const bool trace = std::getenv("VALKYRIE_TRACE_PARTY") != nullptr;
    if (trace) std::fprintf(stderr, "cheat: %s written with the genuine data\n", what);
    return r;
}

// ---- Hooks -------------------------------------------------------------------------------------------------------

void *g_orig_save_data = nullptr, *g_orig_auto_save = nullptr, *g_orig_update_storage = nullptr;
void *g_orig_card_load = nullptr, *g_orig_last_load = nullptr, *g_orig_field_load = nullptr;
void *g_orig_sce_set_party = nullptr, *g_orig_sce_set_battle_party = nullptr;

#define LIFT_ARGS uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, \
                  double, double, double, double, double, double, double, double

lift_x01 hook_save_data(LIFT_ARGS) {
    return with_genuine_save(g_orig_save_data, a0, a1, a2, a3, a4, a5, a6, a7, "save");
}
lift_x01 hook_auto_save(LIFT_ARGS) {
    return with_genuine_save(g_orig_auto_save, a0, a1, a2, a3, a4, a5, a6, a7, "autosave");
}
lift_x01 hook_update_storage(LIFT_ARGS) {
    return with_genuine_save(g_orig_update_storage, a0, a1, a2, a3, a4, a5, a6, a7, "storage save");
}

// A load or a new game: what it puts in memory is genuine. The genuine copy goes in first (a load hook may run
// after another one without loading anything, e.g. Title::FieldLoad after Camp::CardLoadFinish), and only the
// outermost of nested load hooks takes the copy afresh.
int g_load_depth = 0;
lift_x01 after_load(void *orig, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                    uint64_t a6, uint64_t a7, const char *what) {
    if (g.valid && g_load_depth == 0 && data_ready()) put_genuine();
    ++g_load_depth;
    const lift_x01 r = call_orig(orig, a0, a1, a2, a3, a4, a5, a6, a7);
    --g_load_depth;
    if (g_load_depth == 0 && data_ready()) {
        take_genuine();
        apply_all();
        if (flags().any()) {
            std::fprintf(stderr, "cheat: unlock-all applied after %s (characters %d, abilities %d, items %d)\n",
                         what, flags().chars, flags().skills, flags().items);
        }
    }
    return r;
}
lift_x01 hook_card_load(LIFT_ARGS) { return after_load(g_orig_card_load, a0, a1, a2, a3, a4, a5, a6, a7, "a load"); }
lift_x01 hook_last_load(LIFT_ARGS) {
    return after_load(g_orig_last_load, a0, a1, a2, a3, a4, a5, a6, a7, "a field load");
}
lift_x01 hook_field_load(LIFT_ARGS) {
    return after_load(g_orig_field_load, a0, a1, a2, a3, a4, a5, a6, a7, "a new game");
}

// SetItem on both copies: the genuine inventory, then the one on screen.
lift_x01 hook_set_item(LIFT_ARGS) {
    if (!g.valid || !flags().items || !data_ready()) return call_orig(g_orig_set_item, a0, a1, a2, a3, a4, a5, a6, a7);
    static unsigned char ids[kItemCount * 2], counts[kItemCount], fresh[kNewItemsBytes];
    read_items(ids, counts, fresh);
    write_items(g.item_ids, g.item_counts, g.new_items);
    call_orig(g_orig_set_item, a0, a1, a2, a3, a4, a5, a6, a7);
    read_items(g.item_ids, g.item_counts, g.new_items);
    write_items(ids, counts, fresh);
    return call_orig(g_orig_set_item, a0, a1, a2, a3, a4, a5, a6, a7);
}

// The event script's party commands run on the genuine roster: a character the story recruits is really recruited.
lift_x01 party_command(void *orig, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                       uint64_t a6, uint64_t a7) {
    if (!g.valid || !flags().chars || !data_ready()) return call_orig(orig, a0, a1, a2, a3, a4, a5, a6, a7);
    put_genuine_roster();
    const lift_x01 r = call_orig(orig, a0, a1, a2, a3, a4, a5, a6, a7);
    unsigned char *p = ps1_party();
    for (int c = 0; c < kPartyCount; ++c) {
        const unsigned char now = p[c * kPartySize + kRoster];
        if (g.added[c] && now != 0) {
            g.added[c] = false;
            std::fprintf(stderr, "cheat: character %d joined in the story (kept in saves)\n", c + 1);
        }
        if (!g.added[c]) g.roster[c] = now;
    }
    apply_characters();
    for (int c = 0; c < kPartyCount; ++c) g_applied_roster[c] = p[c * kPartySize + kRoster];
    return r;
}
lift_x01 hook_sce_set_party(LIFT_ARGS) {
    return party_command(g_orig_sce_set_party, a0, a1, a2, a3, a4, a5, a6, a7);
}
lift_x01 hook_sce_set_battle_party(LIFT_ARGS) {
    return party_command(g_orig_sce_set_battle_party, a0, a1, a2, a3, a4, a5, a6, a7);
}

#undef LIFT_ARGS

void install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end() || it->second == nullptr) {
        std::fprintf(stderr, "cheat: no function at 0x%lx to hook\n", vaddr);
        return;
    }
    *orig = it->second;
    it->second = hook;
}

void install_hooks() {
    install(0x324168UL, &g_orig_save_data, reinterpret_cast<void *>(&hook_save_data));    // CVPDataBase::SaveData
    install(0x3220c4UL, &g_orig_auto_save, reinterpret_cast<void *>(&hook_auto_save));    // CVPDataBase::AutoSave
    install(0x323cacUL, &g_orig_update_storage, reinterpret_cast<void *>(&hook_update_storage));  // UpdateStorageSaveData
    install(0x4230b8UL, &g_orig_card_load, reinterpret_cast<void *>(&hook_card_load));    // Camp::CardLoadFinish
    install(0x475d98UL, &g_orig_last_load, reinterpret_cast<void *>(&hook_last_load));    // Field::LastDataLoad
    install(0x5ec6b0UL, &g_orig_field_load, reinterpret_cast<void *>(&hook_field_load));  // Title::FieldLoad
    install(0x3fe3b4UL, &g_orig_set_item, reinterpret_cast<void *>(&hook_set_item));      // SetItem
    install(0x45d910UL, &g_orig_sce_set_party, reinterpret_cast<void *>(&hook_sce_set_party));  // Field::SceSetParty
    install(0x45e610UL, &g_orig_sce_set_battle_party, reinterpret_cast<void *>(&hook_sce_set_battle_party));
}

// The camp moves characters between the reserve and the battle party (1 <-> 2), and sends them to Valhalla: a
// character the cheat added stays added while it is 1 or 2; any other state (or 0 after a load) is genuine.
void follow_roster() {
    unsigned char *p = ps1_party();
    for (int c = 0; c < kPartyCount; ++c) {
        const unsigned char now = p[c * kPartySize + kRoster];
        if (now == g_applied_roster[c]) continue;
        if (!(g.added[c] && (now == 1 || now == 2))) {
            g.added[c] = false;
            g.roster[c] = now;
        }
        g_applied_roster[c] = now;
    }
}

int g_frame = 0;

// VALKYRIE_TRACE_PARTY=1: prints the roster and battle slots whenever they change.
void trace_party() {
    static const bool on = std::getenv("VALKYRIE_TRACE_PARTY") != nullptr;
    if (!on || !data_ready()) return;
    static unsigned char last[kPartyCount + 4] = {};
    static bool primed = false;
    unsigned char *p = ps1_party();
    unsigned char *s = work();
    unsigned char now[kPartyCount + 4];
    for (int i = 0; i < kPartyCount; ++i) now[i] = p[i * kPartySize + kRoster];
    for (int i = 0; i < 4; ++i) now[kPartyCount + i] = s[kSlots + i];
    if (!primed || std::memcmp(now, last, sizeof now) != 0) {
        std::fprintf(stderr, "party: frame %d roster", g_frame);
        for (int i = 0; i < kPartyCount; ++i) std::fprintf(stderr, " %d", now[i]);
        std::fprintf(stderr, " slots %d %d %d %d\n", now[25], now[26], now[27], now[28]);
    }
    std::memcpy(last, now, sizeof last);
    primed = true;
}

}  // namespace

// Every frame, from valkyrie_settings_frame.
void valkyrie_unlock_cheats_frame() {
    ++g_frame;
    static bool installed = false;
    if (!installed) {
        installed = true;
        g_flags = Flags{};
        install_hooks();  // always: the switches can be turned on in game (camp settings page)
    }
    trace_party();
    if (g.valid && flags().chars && data_ready()) follow_roster();
}

// The camp settings page changed an unlock switch: the genuine data goes back in with the old switches, is taken
// afresh (memory is then all genuine), and the new switches are applied to it. Before any save is loaded or a new
// game reaches a load hook, memory is genuine already.
void valkyrie_unlock_cheats_refresh() {
    const Flags now;
    if (now.chars == g_flags.chars && now.skills == g_flags.skills && now.items == g_flags.items) return;
    if (!data_ready()) {
        g_flags = now;
        return;
    }
    if (g.valid) put_genuine();
    take_genuine();
    g_flags = now;
    apply_all();
    std::fprintf(stderr, "cheat: unlock-all switches now characters %d, abilities %d, items %d\n", g_flags.chars,
                 g_flags.skills, g_flags.items);
}
