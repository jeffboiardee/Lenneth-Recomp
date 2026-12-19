#include <utility>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Mat4::transpose (ELF 0x734764). The generated body is excluded, and the generated thunk at
// 0x2c6c40 dispatches here through PTR_transpose. Mat4 is column-major, so this swaps across the diagonal.
void cocos2d_Mat4_transpose(Mat4 *self) {
    auto *m = reinterpret_cast<float *>(self);
    std::swap(m[1], m[4]);
    std::swap(m[2], m[8]);
    std::swap(m[3], m[12]);
    std::swap(m[6], m[9]);
    std::swap(m[7], m[13]);
    std::swap(m[11], m[14]);
}

static lift_fn_register lift_reg_mat4_transpose_port(0x734764UL, reinterpret_cast<void *>(&cocos2d_Mat4_transpose));
