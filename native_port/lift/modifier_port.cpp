// cheats.materialize_modifier and cheats.exp_modifier (1-5, 1 = the game's own): the launcher and Options > Cheats &
// Unlocks > Modifiers.
//
// EXP: the game has a Triple EXP extra (CVPDataBase::IsCheatEnable(1)); the multiplier takes its place, so it is
// hidden from the menus and always answers off. The multiplier applies in DrawBattleWinInfo (ELF 0x4fb2c8, each
// fighter's share, handed to GetExperienceParty, 0x3fd928) and in CMenuBattleWinMain::Action (0x34d1ec, the number
// shown, CVPDataBase +0x908).
// Materialize Points: the chapter's allotment (GodCamp::CalcMatPoint, 0x4bc1c0, also shown by CD_MaterialPoint) and
// the field's finds (Field::SceGetMaterialyzePoint, 0x45ecf8, into the PS1 work area +0x168). Converting items to
// points is a trade and stays as it is.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/src/vp_settings.h"

int valkyrie_modifier(const char *key) {
    int v = 1;
    vp_settings_int(key, &v);
    return std::clamp(v, 1, 5);
}

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);
#define ARGS                                                                                                     \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,      \
        double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7
#define PASS(fn) reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7)

void *g_orig_win_info = nullptr, *g_orig_win_action = nullptr, *g_orig_get_exp = nullptr, *g_orig_is_cheat = nullptr;
void *g_orig_calc_mat = nullptr, *g_orig_find_mat = nullptr;
int g_exp = 1;  // the EXP modifier while a battle's result is being worked out or shown, else 1

constexpr long long kMaxExp = 99999999, kMaxPoints = 999999999;

int scaled(int v, int by, long long max) {
    return v > 0 ? static_cast<int>(std::min(static_cast<long long>(v) * by, max)) : v;
}

lift_x01 hook_win_info(ARGS) {
    const int was = g_exp;
    g_exp = valkyrie_modifier("cheats.exp_modifier");
    const lift_x01 r = PASS(g_orig_win_info);
    g_exp = was;
    return r;
}

lift_x01 hook_win_action(ARGS) {
    const int was = g_exp;
    g_exp = valkyrie_modifier("cheats.exp_modifier");
    unsigned char *db = nullptr;
    if (auto **slot = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(0xac0c98UL))) db = *slot;
    int shown = 0;
    if (db != nullptr && g_exp > 1) {
        std::memcpy(&shown, db + 0x908, 4);
        const int more = scaled(shown, g_exp, kMaxExp);
        std::memcpy(db + 0x908, &more, 4);
    }
    const lift_x01 r = PASS(g_orig_win_action);
    if (db != nullptr && g_exp > 1) std::memcpy(db + 0x908, &shown, 4);
    g_exp = was;
    return r;
}

lift_x01 hook_get_exp(ARGS) {
    if (g_exp > 1) {
        const int more = scaled(static_cast<int>(a1), g_exp, kMaxExp);
        std::fprintf(stderr, "modifier: EXP %d x%d = %d\n", static_cast<int>(a1), g_exp, more);
        a1 = static_cast<uint32_t>(more);
    }
    return PASS(g_orig_get_exp);
}

lift_x01 hook_is_cheat(ARGS) {
    if (static_cast<uint32_t>(a1) == 0x1) return lift_x01{0, 0};  // Triple EXP: off the menus, so never on
    return PASS(g_orig_is_cheat);
}

lift_x01 hook_calc_mat(ARGS) {
    lift_x01 r = PASS(g_orig_calc_mat);
    if (const int by = valkyrie_modifier("cheats.materialize_modifier"); by > 1) {
        const int more = scaled(static_cast<int>(r.a), by, kMaxPoints);
        std::fprintf(stderr, "modifier: chapter Materialize Points %d x%d = %d\n", static_cast<int>(r.a), by, more);
        r.a = static_cast<uint32_t>(more);
    }
    return r;
}

lift_x01 hook_find_mat(ARGS) {
    unsigned char *work = nullptr;
    if (auto **slot = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(0xac1b98UL))) work = *slot;
    int before = 0, after = 0;
    if (work != nullptr) std::memcpy(&before, work + 0x168, 4);
    const lift_x01 r = PASS(g_orig_find_mat);
    const int by = valkyrie_modifier("cheats.materialize_modifier");
    if (work != nullptr && by > 1) {
        std::memcpy(&after, work + 0x168, 4);
        if (after > before) {
            const int total = static_cast<int>(
                std::min(before + static_cast<long long>(after - before) * by, kMaxPoints));
            std::memcpy(work + 0x168, &total, 4);
            std::fprintf(stderr, "modifier: found Materialize Points %d x%d\n", after - before, by);
        }
    }
    return r;
}

void install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end()) {
        std::fprintf(stderr, "modifier: nothing registered at 0x%lx\n", vaddr);
        return;
    }
    *orig = it->second;
    it->second = reinterpret_cast<void *>(hook);
}

}  // namespace

void valkyrie_modifier_install() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    install(0x4fb2c8UL, &g_orig_win_info, reinterpret_cast<void *>(&hook_win_info));
    install(0x34d1ecUL, &g_orig_win_action, reinterpret_cast<void *>(&hook_win_action));
    install(0x3fd928UL, &g_orig_get_exp, reinterpret_cast<void *>(&hook_get_exp));
    install(0x321e84UL, &g_orig_is_cheat, reinterpret_cast<void *>(&hook_is_cheat));
    install(0x4bc1c0UL, &g_orig_calc_mat, reinterpret_cast<void *>(&hook_calc_mat));
    install(0x45ecf8UL, &g_orig_find_mat, reinterpret_cast<void *>(&hook_find_mat));
}
