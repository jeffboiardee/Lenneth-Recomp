// CVPSystemData::Save (ELF 0x324648, generated/0x424648.c compiled here under another name) without the "Complete
// Collection" flags (StSaveData +0x20 bits 6 and 7): lift/collection_unlock_port.cpp sets them in memory from
// vp-settings.json after every load, so they never reach VP_SYSTEMDATA and switching the unlock off gives back the
// player's own gallery progress. Save copies StSaveData and writes the copy (_saveBinary) before it returns.
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace system_data_save_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace system_data_save_generated
#define lift_fn_register system_data_save_generated::no_register
#include "native_port/lift/generated/0x424648.c"
#undef lift_fn_register

namespace {

constexpr unsigned char kCollectionCompleteFlags = 0xc0;

unsigned char *system_save() {
    auto *save = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac5e48));
    return save != nullptr ? *reinterpret_cast<unsigned char **>(save) : nullptr;
}

lift_x01 cvp_system_data_save(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                              uint64_t a6, uint64_t a7, double d0, double d1, double d2, double d3, double d4,
                              double d5, double d6, double d7) {
    unsigned char *save = system_save();
    const unsigned char kept = save != nullptr ? save[0x20] & kCollectionCompleteFlags : 0;
    if (save != nullptr) save[0x20] &= ~kCollectionCompleteFlags;
    const lift_x01 r = asm_324648(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    save = system_save();
    if (save != nullptr) save[0x20] |= kept;
    return r;
}

}  // namespace

static lift_fn_register lift_reg_cvp_system_data_save(0x324648UL, reinterpret_cast<void *>(&cvp_system_data_save));
