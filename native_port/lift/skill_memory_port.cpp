// Valkyrie's skills per weapon type, as in the North American PlayStation release: switching her between a sword and
// a bow keeps the skills set for each and brings back the other type's set, where the Android game (like the
// Japanese original) takes all her skills off.
//
// The game: CampDataBaseManager::SetBattleParamater(int chara, bool weapon, PARTYDATA *party) (ELF 0x360730), called by
// attachEqu after every equipment change, recomputes the character's stats. For Valkyrie (chara 1) after a weapon
// change it reads the weapon's bow flag (item table, ELF GOT 0xac3af0: 32-byte entries, byte -7 bit 5) and sets her
// weapon type in PARTYDATA +156 (bit 0 sword, bit 2 bow); when the type changes it zeroes her four skill bytes,
// PARTYDATA +150..+153 (the bytes setSkillABC writes). The party is 236-byte PARTYDATA records from chara 1, either
// the third argument or CVPDataBase (GOT 0xac0c98) +48; Valkyrie's is the first.
//
// The hook keeps her skills before the call; when the type changed, they are remembered for the old type and the new
// type's remembered skills are put back. The two sets are kept beside each save, in <save file>.skills next to
// VP_SaveDataMain_NN (same page, see save_pages_port.cpp): written when the game writes the save
// (save_binary_thread_port.cpp), read when the game reads it (lib_file_manager_load_port.cpp). A save without one, and
// a new game (CMenuNewGame::CMenuNewGame, ELF 0x328070), start with none remembered: as before, the first switch to a
// type starts it empty.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;
std::string valkyrie_save_file_path(const char *name);  // lift/save_path_port.cpp (applies the save page)

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);
#define LIFT_ARGS                                                                                                  \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, double, \
        double, double, double, double, double, double, double

lift_x01 call_orig(void *fn, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                   uint64_t a6, uint64_t a7) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
}

bool install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end()) {
        std::fprintf(stderr, "skill memory: nothing registered at 0x%lx\n", vaddr);
        return false;
    }
    *orig = it->second;
    it->second = hook;
    return true;
}

constexpr int kSkillOffset = 150, kSkillCount = 4, kTypeOffset = 156;
constexpr unsigned char kSword = 0x01, kBow = 0x04;
constexpr char kMagic[4] = {'V', 'S', 'K', '1'};

struct Memory {
    bool valid[2] = {false, false};  // [0] sword, [1] bow
    unsigned char skills[2][kSkillCount] = {};
};
Memory g_memory;

int type_index(unsigned char flags) {
    const unsigned char t = flags & (kSword | kBow);
    return t == kSword ? 0 : t == kBow ? 1 : -1;
}

unsigned char *live_party() {
    const auto *slot = *reinterpret_cast<unsigned char *const *const *>(&LIFT_DATA_AT(0xac0c98UL));
    if (slot == nullptr || *slot == nullptr) return nullptr;
    unsigned char *party = nullptr;
    std::memcpy(&party, *slot + 48, sizeof party);
    return party;
}

std::string sidecar_path(const char *name) { return valkyrie_save_file_path(name) + ".skills"; }

bool is_main_save(const char *name) {
    return name != nullptr && std::strncmp(name, "VP_SaveDataMain_", 16) == 0 && std::strchr(name, '/') == nullptr;
}

void *g_orig_set_battle = nullptr, *g_orig_new_game = nullptr;

lift_x01 hook_set_battle(LIFT_ARGS) {
    const int chara = static_cast<int>(a1);
    const bool weapon = (a2 & 1) != 0;
    unsigned char *party = a3 != 0 ? reinterpret_cast<unsigned char *>(a3) : live_party();
    // Only Valkyrie's weapon changes in the game's own party (not a copy someone passes in).
    const bool watch = chara == 1 && weapon && party != nullptr && party == live_party();
    unsigned char before[kSkillCount] = {};
    int old_type = -1;
    if (watch) {
        std::memcpy(before, party + kSkillOffset, kSkillCount);
        old_type = type_index(party[kTypeOffset]);
    }
    const lift_x01 r = call_orig(g_orig_set_battle, a0, a1, a2, a3, a4, a5, a6, a7);
    if (!watch) return r;
    const int new_type = type_index(party[kTypeOffset]);
    if (old_type < 0 || new_type < 0 || old_type == new_type) return r;
    std::memcpy(g_memory.skills[old_type], before, kSkillCount);
    g_memory.valid[old_type] = true;
    if (g_memory.valid[new_type]) std::memcpy(party + kSkillOffset, g_memory.skills[new_type], kSkillCount);
    std::fprintf(stderr, "skill memory: Valkyrie %s -> %s, skills %02x %02x %02x %02x kept, %02x %02x %02x %02x set\n",
                 old_type == 0 ? "sword" : "bow", new_type == 0 ? "sword" : "bow", before[0], before[1], before[2],
                 before[3], party[kSkillOffset], party[kSkillOffset + 1], party[kSkillOffset + 2],
                 party[kSkillOffset + 3]);
    return r;
}

lift_x01 hook_new_game(LIFT_ARGS) {
    g_memory = Memory{};
    return call_orig(g_orig_new_game, a0, a1, a2, a3, a4, a5, a6, a7);
}

// VALKYRIE_TEST_SKILL_MEMORY=<frame> (tests): at that frame (in a game) Valkyrie's weapon is switched to the first bow
// in the item table and back, through SetBattleParamater as attachEqu calls it, with skills set in between; prints
// "skill memory test: pass" or what went wrong.
void self_test() {
    unsigned char *party = live_party();
    const auto *items = *reinterpret_cast<unsigned char *const *>(&LIFT_DATA_AT(0xac3af0UL));
    if (party == nullptr || items == nullptr) {
        const auto *slot = *reinterpret_cast<unsigned char *const *const *>(&LIFT_DATA_AT(0xac0c98UL));
        std::fprintf(stderr, "skill memory test: no party (db slot %p, db %p, party %p, items %p)\n", (const void *)slot,
                     slot ? (const void *)*slot : nullptr, (void *)party, (const void *)items);
        return;
    }
    const unsigned char *table = items;
    auto weapon = [&]() { std::uint16_t w; std::memcpy(&w, party + 20, 2); return w; };
    auto equip = [&](std::uint16_t id) {
        std::memcpy(party + 20, &id, 2);
        reinterpret_cast<RegFn>(lift_resolve(0x360730UL))(0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    };
    auto is_bow = [&](std::uint16_t id) { return id != 0 && ((table[id * 32 - 7] >> 5) & 1) != 0; };
    const std::uint16_t sword = weapon();
    std::uint16_t bow = 0;
    for (std::uint16_t id = 1; id < 0x264 && bow == 0; ++id) {
        if (is_bow(id)) bow = id;
    }
    if (sword == 0 || is_bow(sword) || bow == 0) {
        std::fprintf(stderr, "skill memory test: no sword (%u) or bow (%u)\n", sword, bow);
        return;
    }
    const unsigned char sword_set[kSkillCount] = {0x11, 0x12, 0, 0}, bow_set[kSkillCount] = {0x21, 0, 0x23, 0};
    std::memcpy(party + kSkillOffset, sword_set, kSkillCount);
    equip(bow);
    const bool empty_first = std::memcmp(party + kSkillOffset, "\0\0\0\0", kSkillCount) == 0;
    std::memcpy(party + kSkillOffset, bow_set, kSkillCount);
    equip(sword);
    const bool sword_back = std::memcmp(party + kSkillOffset, sword_set, kSkillCount) == 0;
    equip(bow);
    const bool bow_back = std::memcmp(party + kSkillOffset, bow_set, kSkillCount) == 0;
    equip(sword);
    std::memset(party + kSkillOffset, 0, kSkillCount);
    std::fprintf(stderr, "skill memory test: %s (sword %u, bow %u: first bow empty %d, sword set back %d, bow set back %d)\n",
                 empty_first && sword_back && bow_back ? "pass" : "FAIL", sword, bow, empty_first, sword_back, bow_back);
}

}  // namespace

// Once per game frame (vp_settings_game_port.cpp).
void valkyrie_skill_memory_frame() {
    static bool installed = false;
    if (!installed) {
        installed = true;
        install(0x360730UL, &g_orig_set_battle, reinterpret_cast<void *>(&hook_set_battle));  // SetBattleParamater
        install(0x328070UL, &g_orig_new_game, reinterpret_cast<void *>(&hook_new_game));  // CMenuNewGame::CMenuNewGame
    }
    static const long test_at = std::getenv("VALKYRIE_TEST_SKILL_MEMORY") ? std::atol(std::getenv("VALKYRIE_TEST_SKILL_MEMORY")) : -1;
    static long frame = 0;
    if (test_at >= 0 && ++frame == test_at) self_test();
}

// The game reads a save file (lib_file_manager_load_port.cpp): a main save brings its remembered skills, or none.
void valkyrie_skill_memory_save_read(const char *name) {
    if (!is_main_save(name)) return;
    g_memory = Memory{};
    std::FILE *f = std::fopen(sidecar_path(name).c_str(), "rb");
    if (f == nullptr) return;
    unsigned char buf[4 + 2 + 2 * kSkillCount];
    if (std::fread(buf, 1, sizeof buf, f) == sizeof buf && std::memcmp(buf, kMagic, 4) == 0) {
        for (int t = 0; t < 2; ++t) {
            g_memory.valid[t] = buf[4 + t] != 0;
            std::memcpy(g_memory.skills[t], buf + 6 + t * kSkillCount, kSkillCount);
        }
        std::fprintf(stderr, "skill memory: read %s.skills (sword %d %02x %02x %02x %02x, bow %d %02x %02x %02x %02x)\n",
                     name, g_memory.valid[0], g_memory.skills[0][0], g_memory.skills[0][1], g_memory.skills[0][2],
                     g_memory.skills[0][3], g_memory.valid[1], g_memory.skills[1][0], g_memory.skills[1][1],
                     g_memory.skills[1][2], g_memory.skills[1][3]);
    }
    std::fclose(f);
}

// The game wrote a save file (save_binary_thread_port.cpp): its remembered skills go beside it.
void valkyrie_skill_memory_save_written(const char *name) {
    if (!is_main_save(name)) return;
    const std::string path = sidecar_path(name);
    if (!g_memory.valid[0] && !g_memory.valid[1]) {
        std::remove(path.c_str());
        return;
    }
    unsigned char buf[4 + 2 + 2 * kSkillCount];
    std::memcpy(buf, kMagic, 4);
    for (int t = 0; t < 2; ++t) {
        buf[4 + t] = g_memory.valid[t] ? 1 : 0;
        std::memcpy(buf + 6 + t * kSkillCount, g_memory.skills[t], kSkillCount);
    }
    std::FILE *f = std::fopen(path.c_str(), "wb");
    if (f == nullptr) return;
    std::fwrite(buf, 1, sizeof buf, f);
    std::fclose(f);
    std::fprintf(stderr, "skill memory: wrote %s.skills\n", name);
}
