#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Camera D2 (ELF 0x7bd43c) and Camera D0 (ELF 0x7bd528). Node::~Node (ELF 0x6fe49c) is reached
// through lift_fcall. The Vec3 and Mat4 members are destroyed by no-op destructors, so they are omitted.

#define PTR_vtable_00bc2d00 LIFT_DATA_AT(0xac2d00)

namespace {

constexpr unsigned long kCameraRefB = 0x460;
constexpr unsigned long kCameraRefA = 0x478;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

}  // namespace

// cocos2d::Camera::~Camera() (D2), ELF 0x7bd43c.
void cocos2d_Camera_dtor_base(void *self) {
    *field<std::uint64_t>(self, 0) = vtable_value(&PTR_vtable_00bc2d00);
    void **refA = field<void *>(self, kCameraRefA);
    if (*refA != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(*refA));
        *refA = nullptr;
    }
    void *refB = *field<void *>(self, kCameraRefB);
    if (refB != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(refB));
    }
    lift_fcall(0x6fe49cUL, self);
}

// cocos2d::Camera::~Camera() (D0, deleting), ELF 0x7bd528.
void cocos2d_Camera_dtor_deleting(void *self) {
    cocos2d_Camera_dtor_base(self);
    lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), self);
}

static lift_fn_register lift_reg_camera_dtor_base(0x7bd43cUL, reinterpret_cast<void *>(&cocos2d_Camera_dtor_base));
static lift_fn_register lift_reg_camera_dtor_deleting(0x7bd528UL,
                                                      reinterpret_cast<void *>(&cocos2d_Camera_dtor_deleting));
