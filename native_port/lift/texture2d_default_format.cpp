// Hand port of cocos2d::Texture2D::setDefaultAlphaPixelFormat (Ghidra 0x885480, vaddr 0x785480).
// The generator emitted only the trap for this symbol, so callers that dispatch through
// PTR_setDefaultAlphaPixelFormat_00bb12a8 reached the abort path. The getter (0x88548c) is generated
// and reads the same DAT_00d8a148 global.

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

namespace {

void texture2d_set_default_alpha_pixel_format(unsigned int format) { DAT_00d8a148 = format; }

}  // namespace

static lift_fn_register lift_reg_texture2d_set_default_alpha_pixel_format(
    0x785480UL, reinterpret_cast<void *>(&texture2d_set_default_alpha_pixel_format));
