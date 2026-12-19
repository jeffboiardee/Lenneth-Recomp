#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of CVPDataBase::creaBackGround(), 0x322a7c, and CVPDataBase::setBackGroundColor(int, int, int), 0x322b28.
// The background FSprite is kept in the global at 0xb23d68 and is null until creaBackGround runs.

namespace {

constexpr unsigned long kBackGroundSpriteSlot = 0xb23d68;
constexpr unsigned long kParentHolderSlot = 0xac4868;
constexpr unsigned long kBackGroundNameVaddr = 0x8dcc47;
constexpr unsigned long kFSpriteSize = 0x18;

void *background_sprite() {
    return reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(kBackGroundSpriteSlot), 0, 8));
}

// CVPDataBase::creaBackGround(). Reads the parent Node at offset 0 of the holder at 0xac4868, as the binary does.
void cvp_crea_back_ground(void *) {
    auto *holder = reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(kParentHolderSlot), 0, 8));
    void *parent = reinterpret_cast<void *>(lift_load(holder, 0, 8));

    void *sprite = ::operator new(kFSpriteSize);
    lift_fcall(0x3a8cdcUL, sprite, parent, 255, reinterpret_cast<const char *>(&LIFT_DATA_AT(kBackGroundNameVaddr)));
    lift_store(&LIFT_DATA_AT(kBackGroundSpriteSlot), reinterpret_cast<uint64_t>(sprite));

    lift_fcall(0x3a8fe0UL, sprite, 640.0f, 360.0f);
    lift_fcall(0x3a90a4UL, sprite, 320.0f, 180.0f);
    lift_fcall(0x3a90bcUL, sprite, static_cast<unsigned char>(255));
}

// CVPDataBase::setBackGroundColor(int, int, int). Does nothing until the background sprite exists.
void cvp_set_back_ground_color(void *, int r, int g, int b) {
    void *sprite = background_sprite();
    if (sprite != nullptr) {
        lift_fcall(0x3a9040UL, sprite, static_cast<unsigned char>(r), static_cast<unsigned char>(g),
                   static_cast<unsigned char>(b));
    }
}

}  // namespace

static lift_fn_register lift_reg_cvp_crea_back_ground(0x322a7cUL, reinterpret_cast<void *>(&cvp_crea_back_ground));
static lift_fn_register lift_reg_cvp_set_back_ground_color(0x322b28UL, reinterpret_cast<void *>(&cvp_set_back_ground_color));
