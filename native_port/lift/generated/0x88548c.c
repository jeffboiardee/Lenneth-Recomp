#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getDefaultAlphaPixelFormat @ 0x88548c

/* cocos2d_Texture2D_getDefaultAlphaPixelFormat() */

undefined4 cocos2d_Texture2D_getDefaultAlphaPixelFormat(void)

{
  return (*(int32_t *)&DAT_00d8a148);
}


static lift_fn_register lift_reg_cocos2d_Texture2D_getDefaultAlphaPixelFormat(0x78548cUL, (void *)static_cast<undefined4 (*)()>(&cocos2d_Texture2D_getDefaultAlphaPixelFormat));
