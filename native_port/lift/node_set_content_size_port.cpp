#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

#include <cmath>
#include <cstring>

// Node::setContentSize(Size const&), Ghidra 0x7ff468 (vaddr 0x6ff468). Size::equals and Size::operator=
// are inlined here: equals uses FLT_EPSILON per component (verified from libMyGame.so at 0x7322e8).
// Anchor-point-in-points is recomputed as contentSize * anchorPoint, at +0x58 from +0x60 and +0x68.
namespace {

bool size_equals(const float *a, const float *b) {
    const float kEpsilon = 1.1920929e-7f;
    return std::fabs(a[0] - b[0]) < kEpsilon && std::fabs(a[1] - b[1]) < kEpsilon;
}

void cocos2d_Node_setContentSize(Node *self, const Size *size) {
    unsigned char *node = reinterpret_cast<unsigned char *>(self);
    float *contentSize = reinterpret_cast<float *>(node + 0x68);
    const float *incoming = reinterpret_cast<const float *>(size);
    if (size_equals(incoming, contentSize)) {
        return;
    }
    contentSize[0] = incoming[0];
    contentSize[1] = incoming[1];
    float *anchorPoint = reinterpret_cast<float *>(node + 0x60);
    float *anchorInPoints = reinterpret_cast<float *>(node + 0x58);
    anchorInPoints[0] = contentSize[0] * anchorPoint[0];
    anchorInPoints[1] = contentSize[1] * anchorPoint[1];
    node[0x70] = 1;
    node[0x138] = 1;
    node[0xf4] = 1;
    node[0x149] = 1;
}

static lift_fn_register lift_reg_node_set_content_size(0x6ff468UL, reinterpret_cast<void *>(&cocos2d_Node_setContentSize));

}  // namespace
