#include <cfloat>
#include <cmath>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::GLView::setFrameSize (Ghidra 0x82d708, vaddr 0x72d708), the virtual slot +0x50 that nativeInit
// calls with the design resolution. The generated body is excluded because it calls Size::operator= and Size::equals,
// which have no host definitions. Size is two floats (width, height). frameSize lives at GLView+0xc and
// designResolutionSize at GLView+0x14; a zero design size takes the frame size.
void cocos2d_GLView_setFrameSize(GLView *self, float width, float height) {
    unsigned char *obj = reinterpret_cast<unsigned char *>(self);
    float *frame = reinterpret_cast<float *>(obj + 0xc);
    float *design = reinterpret_cast<float *>(obj + 0x14);
    frame[0] = width;
    frame[1] = height;
    bool designIsZero = std::fabs(design[0]) < FLT_EPSILON && std::fabs(design[1]) < FLT_EPSILON;
    if (designIsZero) {
        design[0] = frame[0];
        design[1] = frame[1];
    }
}

static lift_fn_register lift_reg_gl_view_set_frame_size(0x72d708UL,
                                                        reinterpret_cast<void *>(&cocos2d_GLView_setFrameSize));

// Ghidra 0x82d6f8 (vaddr 0x72d6f8), virtual slot +0xb0. Returns a pointer to the design resolution Size at GLView+0x14.
void *cocos2d_GLView_getDesignResolutionSize(GLView *self) {
    return reinterpret_cast<unsigned char *>(self) + 0x14;
}

static lift_fn_register lift_reg_gl_view_get_design_resolution_size(
    0x72d6f8UL, reinterpret_cast<void *>(&cocos2d_GLView_getDesignResolutionSize));
