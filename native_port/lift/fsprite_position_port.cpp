// Hand ports of FSprite::getPositionX / getPositionY (ELF 0x3a8ef0 / 0x3a8f0c): a virtual tail call to the wrapped
// cocos2d::Node's getPositionX / getPositionY (vtable +0xd0 / +0xe0), 0 when the sprite has no node. asm2c cannot
// convert them (the tail call is a "br x1" through the vtable). Used by ScrollModule's scroll bar and the field's
// Skip/return-to-title path.
#include "native_port/lift/fn_table.h"

namespace {

float node_float_getter(void *self, unsigned long slot) {
    void *node = *static_cast<void **>(self);
    if (node == nullptr) return 0.0f;
    const unsigned long fn = (*static_cast<unsigned long **>(node))[slot / 8];
    return reinterpret_cast<float (*)(void *)>(lift_resolve(fn))(node);
}

float fsprite_get_position_x(void *self) { return node_float_getter(self, 0xd0); }
float fsprite_get_position_y(void *self) { return node_float_getter(self, 0xe0); }

}  // namespace

static lift_fn_register lift_reg_fsprite_get_position_x(0x3a8ef0UL, reinterpret_cast<void *>(&fsprite_get_position_x));
static lift_fn_register lift_reg_fsprite_get_position_y(0x3a8f0cUL, reinterpret_cast<void *>(&fsprite_get_position_y));
