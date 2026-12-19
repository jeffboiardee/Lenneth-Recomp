#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// cocos2d::Mat4::createOrthographicOffCenter(float, float, float, float, float, float, Mat4 *), Ghidra 0x832b5c.
// The generator skips members whose signature names cocos2d:: types. Parameters are (left, right, bottom, top,
// zNear, zFar, out). Offsets are byte offsets into a column-major float[16], and the write order matches the
// decompile. Global linkage (not anonymous) because scene_node_port.cpp calls it by name.
void cocos2d_Mat4_createOrthographicOffCenter(float left, float right, float bottom, float top, float zNear,
                                              float zFar, Mat4 *out) {
    float *m = reinterpret_cast<float *>(out);
    std::memset(m, 0, 0x40);
    m[0] = 2.0f / (right - left);
    m[5] = 2.0f / (top - bottom);
    m[10] = 2.0f / (zNear - zFar);
    m[12] = (left + right) / (left - right);
    m[13] = (bottom + top) / (bottom - top);
    m[14] = (zNear + zFar) / (zNear - zFar);
    m[15] = 1.0f;
}

namespace {

static lift_fn_register lift_reg_mat4_create_orthographic_off_center(
    0x732b5cUL, reinterpret_cast<void *>(static_cast<void (*)(float, float, float, float, float, float, Mat4 *)>(
                     &cocos2d_Mat4_createOrthographicOffCenter)));

}  // namespace
