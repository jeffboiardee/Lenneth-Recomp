#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getContentSizeInPixels @ 0x8823dc

/* cocos2d_Texture2D_getContentSizeInPixels() */

Texture2D * __thiscall cocos2d_Texture2D_getContentSizeInPixels(Texture2D *self)

{
  return (Texture2D *)(((unsigned char *)self) + 0x24);
}


static lift_fn_register lift_reg_cocos2d_Texture2D_getContentSizeInPixels(0x7823dcUL, (void *)static_cast<Texture2D * (*)(Texture2D *)>(&cocos2d_Texture2D_getContentSizeInPixels));
