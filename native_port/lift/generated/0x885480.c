#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDefaultAlphaPixelFormat @ 0x885480

/* cocos2d_Texture2D_setDefaultAlphaPixelFormat(cocos2d::Texture2D::PixelFormat) */

void cocos2d_Texture2D_setDefaultAlphaPixelFormat(undefined4 param_1)

{
  *(uint32_t *)&DAT_00d8a148 = (uint32_t)(param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_setDefaultAlphaPixelFormat(0x785480UL, (void *)static_cast<void (*)(undefined4)>(&cocos2d_Texture2D_setDefaultAlphaPixelFormat));
