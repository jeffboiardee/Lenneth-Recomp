// Collection and Extras: as after the "Complete Collection" purchase, every Movie Gallery and Voice Collection item
// is available, unless vp-settings.ini turns that off (cheats.unlock_movie_gallery / cheats.unlock_voice_gallery,
// default off). The purchase sets two flags in the system save data (CVPSystemData::StSaveData, singleton at
// s_pInstance GOT 0xac5e48) byte +0x20:
//   bit 7: movie collection complete (CVPDataBase::IsMovieCollectionRate100, ELF 0x3253f4, then counts all 12 movies)
//   bit 6: voice collection complete (CVPDataBase::IsVoiceCollectionRate100, ELF 0x3252c0)
// Off, each gallery shows only what the player has unlocked (the flags cleared: nothing can be bought here).
//
// The flags are set or cleared after CVPSystemData::Load (ELF 0x324e28, generated/0x424e28.c compiled here under
// another name) and kept out of the system save: CVPSystemData::Save (ELF 0x324648, lift/system_data_save_port.cpp)
// writes them as clear, so turning the setting off later gives back the player's own progress. Load then applies vp-settings.ini's game options
// (lift/vp_settings_game_port.cpp).
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/src/vp_settings.h"

void valkyrie_settings_after_system_load();

namespace collection_unlock_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace collection_unlock_generated
#define lift_fn_register collection_unlock_generated::no_register
#include "native_port/lift/generated/0x424e28.c"
#undef lift_fn_register

namespace {

constexpr unsigned char kMovieCollectionComplete = 0x80, kVoiceCollectionComplete = 0x40;
constexpr unsigned char kCollectionCompleteFlags = kMovieCollectionComplete | kVoiceCollectionComplete;

unsigned char *system_save() {
    auto *save = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac5e48));
    return save != nullptr ? *reinterpret_cast<unsigned char **>(save) : nullptr;
}

bool cheat_on(const char *path) {
    bool on = false;  // the gallery unlocks are off unless switched on
    vp_settings_bool(path, &on);
    return on;
}
constexpr std::uint32_t kAllDlcBought = 0xedf;

void unlock_collection() {
    unsigned char *save = system_save();
    if (save == nullptr) return;
    unsigned char flags = save[0x20] & ~kCollectionCompleteFlags;
    if (cheat_on("cheats.unlock_movie_gallery")) flags |= kMovieCollectionComplete;
    if (cheat_on("cheats.unlock_voice_gallery")) flags |= kVoiceCollectionComplete;
    save[0x20] = flags;
    // Every Extras (DLC shop) purchase as bought: CDLCItemRecover::ActionBuy (ELF 0x32b540) sets bit
    // table_0x8dd784[table_0x8dd7d8[id - 1]] of the u32 at +0x1c for DLC ids 1..10, which gives bits 0-4, 6, 7, 9-11.
    std::uint32_t bought = 0;
    std::memcpy(&bought, save + 0x1c, 4);
    bought |= kAllDlcBought;
    std::memcpy(save + 0x1c, &bought, 4);
}

lift_x01 cvp_system_data_load(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                              uint64_t a6, uint64_t a7, double d0, double d1, double d2, double d3, double d4,
                              double d5, double d6, double d7) {
    const lift_x01 r = asm_324e28(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    unlock_collection();
    valkyrie_settings_after_system_load();
    return r;
}


}  // namespace

static lift_fn_register lift_reg_cvp_system_data_load(0x324e28UL, reinterpret_cast<void *>(&cvp_system_data_load));

// Collection screen (CMenuLibrary, constructor ELF 0x330a5c, generated/0x430a5c.c compiled here under another name):
// the "Complete Collection" button (StInfoSSAE at +0x98) is a store purchase, which this build cannot make: hidden and
// unbound whether or not the collection is complete.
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

// For lift/camp_settings_menu_port.cpp: the gallery switches changed in game.
void valkyrie_collection_unlock_apply() { unlock_collection(); }
