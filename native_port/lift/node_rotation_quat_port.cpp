#include <cmath>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Ghidra 0x7fedc4 (vaddr 0x6fedc4). Node::setRotationQuat(Quaternion const &). The quaternion is stored at
// +0x1c..+0x28 as x, y, z, w. The Euler angles are derived from it in degrees, and three dirty flags are set.
namespace {

void cocos2d_Node_setRotationQuat(Node *self, const float *q) {
    auto *node = reinterpret_cast<unsigned char *>(self);
    float *stored = reinterpret_cast<float *>(node + 0x1c);
    stored[0] = q[0];
    stored[1] = q[1];
    stored[2] = q[2];
    stored[3] = q[3];

    const float x = stored[0];
    const float y = stored[1];
    const float z = stored[2];
    const float w = stored[3];

    const float roll = std::atan2(2.0f * (y * z + x * w), 1.0f - 2.0f * (x * x + y * y));
    const float sinPitch = 2.0f * (y * w - x * z);
    const float pitchArg = (-1.0f <= sinPitch) ? std::fmin(sinPitch, 1.0f) : -1.0f;
    const float pitch = std::asin(pitchArg);
    const float yaw = std::atan2(2.0f * (x * y + z * w), 1.0f - 2.0f * (y * y + z * z));

    node[0x138] = 1;
    node[0xf4] = 1;
    *reinterpret_cast<float *>(node + 0xc) = roll * 57.29578;
    *reinterpret_cast<float *>(node + 0x10) = pitch * 57.29578;
    *reinterpret_cast<float *>(node + 0x14) = yaw * -57.29578;
    *reinterpret_cast<float *>(node + 0x18) = yaw * -57.29578;
    node[0x149] = 1;
}

static lift_fn_register lift_reg_node_set_rotation_quat(0x6fedc4UL, reinterpret_cast<void *>(&cocos2d_Node_setRotationQuat));

}  // namespace
