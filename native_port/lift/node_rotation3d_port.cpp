#include <cmath>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Ghidra 0x7feb68 (vaddr 0x6feb68). Node::setRotation3D(Vec3 const &). Nothing happens when x, y, and z all match the
// stored Euler angles. Otherwise the three dirty flags are set, the angles are stored (z is written to +0x14 and +0x18),
// and the quaternion at +0x1c..+0x28 is rebuilt from half-angle sines and cosines. The z angle is negated, and NaN z
// becomes 0.
namespace {

void cocos2d_Node_setRotation3D(Node *self, const float *v) {
    auto *node = reinterpret_cast<unsigned char *>(self);
    float *euler = reinterpret_cast<float *>(node + 0xc);
    if (euler[0] == v[0] && euler[1] == v[1] && euler[2] == v[2]) {
        return;
    }

    node[0x138] = 1;
    node[0xf4] = 1;
    node[0x149] = 1;
    euler[0] = v[0];
    euler[1] = v[1];
    euler[2] = v[2];
    euler[3] = v[2];

    const float x = v[0];
    const float y = v[1];
    const float z = v[2];
    float zHalf = static_cast<float>(z * 0.5 * -0.017453292);
    if (std::isnan(z)) {
        zHalf = 0.0f;
    }
    const float xHalf = static_cast<float>(x * 0.5 * 0.017453292);
    const float yHalf = static_cast<float>(y * 0.5 * 0.017453292);

    const float s1 = std::sin(xHalf), c1 = std::cos(xHalf);
    const float s2 = std::sin(yHalf), c2 = std::cos(yHalf);
    const float s3 = std::sin(zHalf), c3 = std::cos(zHalf);

    float *quat = reinterpret_cast<float *>(node + 0x1c);
    quat[0] = s1 * c2 * c3 - c1 * s2 * s3;
    quat[1] = c1 * s2 * c3 + s1 * c2 * s3;
    quat[2] = c1 * c2 * s3 - s1 * s2 * c3;
    quat[3] = c1 * c2 * c3 + s1 * s2 * s3;
}

static lift_fn_register lift_reg_node_set_rotation3d(0x6feb68UL, reinterpret_cast<void *>(&cocos2d_Node_setRotation3D));

}  // namespace
