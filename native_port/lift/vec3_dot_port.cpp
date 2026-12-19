#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Vec3::dot (Ghidra 0x8362f4, vaddr 0x7362f4). The generated body reads the y and z lanes as one
// 64-bit integer and converts it to float, which is not a lane read, so the file is excluded from the build.
float cocos2d_Vec3_dot(Vec3 *a, Vec3 *b) {
    const float *x = reinterpret_cast<const float *>(a);
    const float *y = reinterpret_cast<const float *>(b);
    return x[0] * y[0] + x[1] * y[1] + x[2] * y[2];
}

static lift_fn_register lift_reg_vec3_dot(0x7362f4UL,
                                          reinterpret_cast<void *>(static_cast<float (*)(Vec3 *, Vec3 *)>(&cocos2d_Vec3_dot)));
