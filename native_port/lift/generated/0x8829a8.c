#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithImage @ 0x8829a8

/* cocos2d_Texture2D_initWithImage(cocos2d::Image*) */

void __thiscall cocos2d_Texture2D_initWithImage(Texture2D *self,Image *param_1)

{
  cocos2d_Texture2D_initWithImage(self,param_1,lift_load_arg(&DAT_00d8a148));
  return;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_initWithImage(0x7829a8UL, (void *)static_cast<void (*)(Texture2D *, Image *)>(&cocos2d_Texture2D_initWithImage));
