#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

// Port of cocos2d::Mat4::Mat4(Mat4 const&) (vaddr 0x732778). Copies the 16 floats of the source matrix.
void mat4_copy_ctor(void *self, const void *src) {
    std::memcpy(self, src, 64);
}

// Mat4 has a trivial destructor (the guest body at 0x73278c is a bare ret).
void mat4_dtor(void *self) {
    (void)self;
}

}  // namespace

static lift_fn_register lift_reg_mat4_copy_ctor(0x732778UL, reinterpret_cast<void *>(&mat4_copy_ctor));
static lift_fn_register lift_reg_mat4_dtor(0x73278cUL, reinterpret_cast<void *>(&mat4_dtor));
