#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::CameraBackgroundDepthBrush D2 (ELF 0x7bea50) and D0 (ELF 0x7bead0). The Vec3 and Ref
// destructors are empty, so they are omitted. The brush's own Ref at +0x10 is released when non-null.

#define PTR_vtable_00bc5a68 LIFT_DATA_AT(0xac5a68)
#define PTR_vtable_00bc3418 LIFT_DATA_AT(0xac3418)

namespace {

constexpr unsigned long kBrushRef = 0x10;

std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

}  // namespace

// cocos2d::CameraBackgroundDepthBrush::~CameraBackgroundDepthBrush() (D2), ELF 0x7bea50.
void cocos2d_CameraBackgroundDepthBrush_dtor_base(void *self) {
    *reinterpret_cast<std::uint64_t *>(self) = vtable_value(&PTR_vtable_00bc3418);
    void *ref = *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + kBrushRef);
    if (ref != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(ref));
    }
}

// cocos2d::CameraBackgroundDepthBrush::~CameraBackgroundDepthBrush() (D0, deleting), ELF 0x7bead0.
void cocos2d_CameraBackgroundDepthBrush_dtor_deleting(void *self) {
    cocos2d_CameraBackgroundDepthBrush_dtor_base(self);
    lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), self);
}

static lift_fn_register lift_reg_depth_brush_dtor_base(0x7bea50UL,
                                                       reinterpret_cast<void *>(&cocos2d_CameraBackgroundDepthBrush_dtor_base));
static lift_fn_register lift_reg_depth_brush_dtor_deleting(
    0x7bead0UL, reinterpret_cast<void *>(&cocos2d_CameraBackgroundDepthBrush_dtor_deleting));
