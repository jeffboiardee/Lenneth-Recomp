#include "native_port/lift/fn_table.h"

namespace {

constexpr unsigned long kMat4TransformVector = 0x734574UL;

// Mat4::transformVector(float x, float y, float z, float w, Vec3* out) const.
// The original is a tail-jump to MathUtil::transformVec4, whose generated prototype is variadic and
// cannot be called with float arguments on arm64, so the column-major transform is written out here.
// Only x, y, z are written, matching the original.
void mat4_transform_vector(const float *m, float x, float y, float z, float w, float *out) {
    out[0] = m[0] * x + m[4] * y + m[8] * z + m[12] * w;
    out[1] = m[1] * x + m[5] * y + m[9] * z + m[13] * w;
    out[2] = m[2] * x + m[6] * y + m[10] * z + m[14] * w;
}

lift_fn_register reg_mat4_transform_vector(kMat4TransformVector, reinterpret_cast<void *>(&mat4_transform_vector));

}  // namespace
