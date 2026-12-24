#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// cocos2d::Node::setPosition3D(Vec3 const &), Ghidra 0x7ff298 (vaddr 0x6ff298). The generator skips
// members whose signature names cocos2d:: types. The decompile tail-calls two virtual slots: +0xf8 with z,
// then +0xb8 with x and y.
namespace {

void cocos2d_Node_setPosition3D(Node *self, const float *pos) {
    const auto vptr = *reinterpret_cast<std::uint64_t *>(self);
    lift_icall(reinterpret_cast<void *>(vptr + 0xf8), self, pos[2]);
    lift_icall(reinterpret_cast<void *>(vptr + 0xb8), self, pos[0], pos[1]);
}

// Ghidra 0x7ff32c. Writes z only when it changes and sets three dirty flags.
void cocos2d_Node_setPositionZ(Node *self, float z) {
    auto *node = reinterpret_cast<unsigned char *>(self);
    if (*reinterpret_cast<float *>(node + 0x40) == z) {
        return;
    }
    node[0x138] = 1;
    node[0xf4] = 1;
    node[0x149] = 1;
    *reinterpret_cast<float *>(node + 0x40) = z;
}

static lift_fn_register lift_reg_node_set_position3d(0x6ff298UL, reinterpret_cast<void *>(&cocos2d_Node_setPosition3D));
// 0x6ff32c (setPositionZ) and 0x6ff260 (setPosition) are registered by sprite_setters_port.cpp; these copies are
// kept for direct callers by name.

// Ghidra 0x7ff260. Writes x and y only when either changes, then sets the same dirty flags as setPositionZ and clears +0x4c.
void cocos2d_Node_setPosition(Node *self, float x, float y) {
    auto *node = reinterpret_cast<unsigned char *>(self);
    if (*reinterpret_cast<float *>(node + 0x38) == x && *reinterpret_cast<float *>(node + 0x3c) == y) {
        return;
    }
    *reinterpret_cast<float *>(node + 0x38) = x;
    *reinterpret_cast<float *>(node + 0x3c) = y;
    node[0x138] = 1;
    node[0xf4] = 1;
    node[0x149] = 1;
    node[0x4c] = 0;
}


// Ghidra 0x7ff2d8. Returns the position through the sret pointer, which the lifter passes as the first argument.
void cocos2d_Node_getPosition3D(float *out, const Node *self) {
    const auto *node = reinterpret_cast<const unsigned char *>(self);
    out[0] = *reinterpret_cast<const float *>(node + 0x38);
    out[1] = *reinterpret_cast<const float *>(node + 0x3c);
    out[2] = *reinterpret_cast<const float *>(node + 0x40);
}

static lift_fn_register lift_reg_node_get_position3d(0x6ff2d8UL, reinterpret_cast<void *>(&cocos2d_Node_getPosition3D));

// cocos2d::Node::getPositionX / getPositionY (Ghidra 0x7ff2e8 / 0x7ff300). The result belongs in s0, where float callers
// read it (FSprite::getPositionX/Y: the Tips pages jumped sideways when scrolled while only x0 was set). Bodies that
// Ghidra typed as undefined4 go through lift_icall, which returns x0, so the bit pattern is left there as well.
#if defined(__aarch64__)
__attribute__((naked)) float cocos2d_Node_getPositionX(const Node *) {
    __asm__("ldr s0, [x0, #0x38]\n\tfmov w0, s0\n\tret");
}
__attribute__((naked)) float cocos2d_Node_getPositionY(const Node *) {
    __asm__("ldr s0, [x0, #0x3c]\n\tfmov w0, s0\n\tret");
}
#else
// lift_float_and_word (win/lift_abi.h) is stored in both registers.
lift_float_and_word cocos2d_Node_getPositionX(const Node *self) {
    return {*reinterpret_cast<const float *>(reinterpret_cast<const unsigned char *>(self) + 0x38)};
}
lift_float_and_word cocos2d_Node_getPositionY(const Node *self) {
    return {*reinterpret_cast<const float *>(reinterpret_cast<const unsigned char *>(self) + 0x3c)};
}
#endif

static lift_fn_register lift_reg_node_get_positionx(0x6ff2e8UL, reinterpret_cast<void *>(&cocos2d_Node_getPositionX));
static lift_fn_register lift_reg_node_get_positiony(0x6ff300UL, reinterpret_cast<void *>(&cocos2d_Node_getPositionY));

}  // namespace
