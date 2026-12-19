#include <cmath>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// cocos2d::Mat4::createPerspective(float, float, float, float, Mat4 *), Ghidra 0x832a0c. The generator
// skips members whose signature names cocos2d:: types. Offsets are byte offsets into a column-major
// float[16], and the write order matches the decompile. When the half-angle tangent is near zero, the
// matrix is left as is.

// Global linkage with the engine_stubs.h signature: scene_node_port.cpp calls this by name.
void cocos2d_Mat4_createPerspective(float fovyDeg, float aspect, float nearZ, float farZ, Mat4 *out) {
    const float half = fovyDeg * 0.017453292f * 0.5f;
    const float rem = std::fmod(half, 1.5707964f);
    if (std::fabs(rem) < 1e-6f) {
        return;
    }
    const float invDepth = 1.0f / (farZ - nearZ);
    const float tanHalf = std::tan(half);
    float *m = reinterpret_cast<float *>(out);
    std::memset(out, 0, 0x40);
    m[5] = 1.0f / tanHalf;
    m[10] = -((nearZ + farZ) * invDepth);
    m[11] = -1.0f;
    m[0] = (1.0f / aspect) * (1.0f / tanHalf);
    m[14] = farZ * -2.0f * nearZ * invDepth;
}

static lift_fn_register lift_reg_mat4_create_perspective(0x732a0cUL, reinterpret_cast<void *>(&cocos2d_Mat4_createPerspective));
