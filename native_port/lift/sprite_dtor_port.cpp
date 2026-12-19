#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Sprite D2/D1 (ELF 0x715110) and Sprite D0 (ELF 0x7151f0). The Vec3 and Mat4
// members are 4-byte no-op destructors and are omitted. PolygonInfo (0x72121c) and TrianglesCommand
// (0x78c114) are reached through lift_fcall.

#define PTR_vtable_00bc4488 LIFT_DATA_AT(0xac4488)

namespace {

constexpr unsigned long kSpriteSecondaryVptr = 0x2c0;
constexpr unsigned long kSpriteRefB = 0x330;
constexpr unsigned long kSpriteRefA = 0x338;
constexpr unsigned long kSpriteTriangles = 0x340;
constexpr unsigned long kSpritePolygon = 0x468;
constexpr unsigned long kSpriteOwnedFlag = 0x4b8;
constexpr unsigned long kSpriteOwnedBuf = 0x4c8;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

std::uint64_t vptr_at(const void *slot, unsigned long off) {
    return lift_load(slot, 0, 8) + off;
}

}  // namespace

// cocos2d::Sprite::~Sprite() (D2/D1), ELF 0x715110.
void cocos2d_Sprite_dtor_base(void *self) {
    *field<std::uint64_t>(self, 0) = vptr_at(&PTR_vtable_00bc4488, 0x10);
    *field<std::uint64_t>(self, kSpriteSecondaryVptr) = vptr_at(&PTR_vtable_00bc4488, 0x638);

    void **refA = field<void *>(self, kSpriteRefA);
    if (*refA != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(*refA));
    }
    void **refB = field<void *>(self, kSpriteRefB);
    if (*refB != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(*refB));
    }

    if ((*field<unsigned char>(self, kSpriteOwnedFlag) & 1) != 0) {
        lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), *field<void *>(self, kSpriteOwnedBuf));
    }
    lift_fcall(0x72121cUL, field<void>(self, kSpritePolygon));
    lift_fcall(0x78c114UL, field<void>(self, kSpriteTriangles));
    lift_fcall(0x6fe49cUL, self);
}

// cocos2d::Sprite::~Sprite() (D0, deleting), ELF 0x7151f0.
void cocos2d_Sprite_dtor_deleting(void *self) {
    cocos2d_Sprite_dtor_base(self);
    lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), self);
}

static lift_fn_register lift_reg_sprite_dtor_base(0x715110UL, reinterpret_cast<void *>(&cocos2d_Sprite_dtor_base));
static lift_fn_register lift_reg_sprite_dtor_deleting(0x7151f0UL,
                                                      reinterpret_cast<void *>(&cocos2d_Sprite_dtor_deleting));
