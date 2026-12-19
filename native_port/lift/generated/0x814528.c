#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createWithTexture @ 0x814528

/* cocos2d_Sprite_createWithTexture__0x814528(cocos2d::Texture2D*) */

Sprite * cocos2d_Sprite_createWithTexture__0x814528(Texture2D *param_1)

{
  Sprite *self;
  ulong uVar1;
  
  self = (Sprite *)(lift_new(0x4e0));
  if (self != (Sprite *)0x0) {
                    /* try { // try from 00814550 to 00814557 has its CatchHandler @ 008145a0 */
    cocos2d_Sprite_Sprite(self);
    uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5b8), self,param_1);
    if ((uVar1 & 1) == 0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (Sprite *)0x0;
    }
    else {
      cocos2d_Ref_autorelease((Ref *)self);
    }
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_Sprite_createWithTexture__0x814528(0x714528UL, (void *)static_cast<Sprite * (*)(Texture2D *)>(&cocos2d_Sprite_createWithTexture__0x814528));
