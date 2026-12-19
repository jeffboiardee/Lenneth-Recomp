#include "native_port/lift/fn_table.h"

// Camera is incomplete in the lifted code, so the field offsets come from the Ghidra decompile of 0x8be414.
extern "C" int cocos2d_Camera_getRenderOrder(void *self) {
    unsigned char *camera = static_cast<unsigned char *>(self);
    void *group = *reinterpret_cast<void **>(camera + 0x478);
    int order = 0x7f00;
    if (group != nullptr) {
        order = static_cast<int>(*(static_cast<unsigned char *>(group) + 0x15)) << 8;
    }
    return order + static_cast<char>(camera[0x459]);
}

static lift_fn_register lift_reg_camera_render_order(0x7be414UL, reinterpret_cast<void *>(&cocos2d_Camera_getRenderOrder));
static lift_fn_register lift_reg_camera_render_order_thunk(0x2c6a80UL, reinterpret_cast<void *>(&cocos2d_Camera_getRenderOrder));
