// The party's bars in battle (CButtonAttack: name, HP, CT gauge, the attack button; one per formation slot) are
// packed to the right: with fewer than four characters the game leaves an empty slot's place blank between the bars
// (the slots' places, left to right: slots 0, 2, 1, 3). The filled slots keep their order and take the rightmost
// places, so the bars sit together at the right edge.
//
// CButtonAttack (ELF; this+8 the slot, this+144 / +148 the bar's base position, set by setupSpriteStudioData 0x346340
// from the table at 0x8e2fe8): Draw (0x346e44) places every part of the bar from the base, and the touch areas follow
// the parts, so the base x is set before each Draw. A slot is empty when its formation entry (CVPDataBase +80, 24
// bytes a slot) is negative, which is also how Draw decides to hide it.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);
#define LIFT_ARGS                                                                                                   \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, double d0, \
        double d1, double, double, double, double, double, double

lift_x01 call_orig(void *fn, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                   uint64_t a7) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
}

void install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end()) {
        std::fprintf(stderr, "party bars: nothing registered at 0x%lx\n", vaddr);
        return;
    }
    *orig = it->second;
    it->second = hook;
}

template <typename T>
T rd(const unsigned char *p, unsigned long off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

// The slot's x on screen in the game's layout (the table setupSpriteStudioData reads: 12 bytes a slot, x and y).
float slot_x(int slot) {
    float x;
    std::memcpy(&x, &LIFT_DATA_AT(0x8e2fe8UL + 12UL * static_cast<unsigned long>(slot)), 4);
    return x;
}

// The x the slot's bar is drawn at: the filled slots, in their left-to-right order, take the rightmost places.
bool packed_x(int slot, float *out) {
    unsigned char **pdb = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(0xac0c98UL));  // CVPDataBase::s_pInstance
    const unsigned char *db = pdb != nullptr ? *pdb : nullptr;
    const unsigned char *form = db != nullptr ? rd<const unsigned char *>(db, 80) : nullptr;
    if (form == nullptr || slot < 0 || slot > 3) return false;
    int order[4] = {0, 1, 2, 3};
    for (int i = 1; i < 4; ++i)  // the slots by x
        for (int j = i; j > 0 && slot_x(order[j]) < slot_x(order[j - 1]); --j) std::swap(order[j], order[j - 1]);
    int filled[4], n = 0;
    for (int s : order)
        if (rd<std::int32_t>(form, 24UL * static_cast<unsigned long>(s)) >= 0) filled[n++] = s;
    for (int k = 0; k < n; ++k)
        if (filled[k] == slot) {
            *out = slot_x(order[4 - n + k]);
            return true;
        }
    return false;
}

void *g_orig_draw = nullptr;
lift_x01 hook_draw(LIFT_ARGS) {
    auto *b = reinterpret_cast<unsigned char *>(a0);
    float x;
    if (packed_x(rd<std::int32_t>(b, 8), &x)) std::memcpy(b + 144, &x, 4);  // the bar's base position
    return call_orig(g_orig_draw, a0, a1, a2, a3, a4, a5, a6, a7);
}

}  // namespace

void valkyrie_party_bars_install() {
    static bool done = false;
    if (done) return;
    done = true;
    install(0x346e44UL, &g_orig_draw, reinterpret_cast<void *>(&hook_draw));  // CButtonAttack::Draw
}
