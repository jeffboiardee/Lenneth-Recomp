// Collection unlocked: every Movie Gallery and Voice Collection item is available from the start, as after the
// "Complete Collection" purchase. That purchase sets two flags in the system save data (CVPSystemData::StSaveData,
// singleton at s_pInstance GOT 0xac5e48) byte +0x20:
//   bit 7: movie collection complete (CVPDataBase::IsMovieCollectionRate100, ELF 0x3253f4, then counts all 12 movies)
//   bit 6: voice collection complete (CVPDataBase::IsVoiceCollectionRate100, ELF 0x3252c0)
// With both set, IsDLCVoiceAndMovieCollectionAvailableForPurchase (ELF 0x325514) is false and the Collection screen
// drops its "Complete Collection" button.
//
// The flags are set after CVPSystemData::Load (ELF 0x324e28, generated/0x424e28.c compiled here under another name),
// so they also hold for a save written before this change, and the next save keeps them.
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace collection_unlock_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace collection_unlock_generated
#define lift_fn_register collection_unlock_generated::no_register
#include "native_port/lift/generated/0x424e28.c"
#undef lift_fn_register

namespace {

constexpr unsigned char kCollectionCompleteFlags = 0xc0;

void unlock_collection() {
    auto *save = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac5e48));
    save = save != nullptr ? *reinterpret_cast<unsigned char **>(save) : nullptr;
    if (save != nullptr) save[0x20] |= kCollectionCompleteFlags;
}

lift_x01 cvp_system_data_load(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                              uint64_t a6, uint64_t a7, double d0, double d1, double d2, double d3, double d4,
                              double d5, double d6, double d7) {
    const lift_x01 r = asm_324e28(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    unlock_collection();
    return r;
}

}  // namespace

static lift_fn_register lift_reg_cvp_system_data_load(0x324e28UL, reinterpret_cast<void *>(&cvp_system_data_load));

// Collection screen (CMenuLibrary, constructor ELF 0x330a5c, generated/0x430a5c.c compiled here under another name):
// with the collection complete the constructor greys out the "Complete Collection" button (StInfoSSAE at +0x98) and
// unbinds its touch; it is hidden as well.
namespace collection_screen_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace collection_screen_generated
#define lift_fn_register collection_screen_generated::no_register
#define CMenuLibrary_CMenuLibrary CMenuLibrary_CMenuLibrary_generated
#include "native_port/lift/generated/0x430a5c.c"
#undef CMenuLibrary_CMenuLibrary
#undef lift_fn_register

void CMenuLibrary_CMenuLibrary(CMenuLibrary *self) {
    CMenuLibrary_CMenuLibrary_generated(self);
    auto *button = *reinterpret_cast<unsigned char **>(reinterpret_cast<unsigned char *>(self) + 0x98);
    if (button != nullptr) {
        button[0x5] = 0;   // touch
        button[0x6] = 0;   // active
        button[0xa1] = 0;  // drawn (StInfoSSAE::SetDisp, ELF 0x2e7670)
    }
}

static lift_fn_register lift_reg_collection_screen_ctor(0x330a5cUL, reinterpret_cast<void *>(&CMenuLibrary_CMenuLibrary));
