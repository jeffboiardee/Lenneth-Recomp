#include <cstdint>

#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Node::setScale(float) (ELF 0x6ff12c). It stores the uniform scale at +0x2c/+0x30/+0x34 and
// sets the dirty flags at +0x138, +0xf4, and +0x149. An unchanged scale is a no-op.

namespace {

constexpr unsigned long kScaleXOffset = 0x2c;
constexpr unsigned long kScaleYOffset = 0x30;
constexpr unsigned long kScaleZOffset = 0x34;
constexpr unsigned long kDirtyFlagA = 0x138;
constexpr unsigned long kDirtyFlagB = 0xf4;
constexpr unsigned long kDirtyFlagC = 0x149;

void node_set_scale(void *self, float scale) {
    auto *node = static_cast<unsigned char *>(self);
    if (*reinterpret_cast<float *>(node + kScaleXOffset) == scale &&
        *reinterpret_cast<float *>(node + kScaleYOffset) == scale &&
        *reinterpret_cast<float *>(node + kScaleZOffset) == scale) {
        return;
    }
    *reinterpret_cast<float *>(node + kScaleYOffset) = scale;
    *reinterpret_cast<float *>(node + kScaleZOffset) = scale;
    *reinterpret_cast<float *>(node + kScaleXOffset) = scale;
    node[kDirtyFlagA] = 1;
    node[kDirtyFlagB] = 1;
    node[kDirtyFlagC] = 1;
}

}  // namespace

static lift_fn_register lift_reg_node_set_scale(0x6ff12cUL, reinterpret_cast<void *>(&node_set_scale));
