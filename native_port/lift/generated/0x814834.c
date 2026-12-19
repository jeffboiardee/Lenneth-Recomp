#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createWithSpriteFrame @ 0x814834

/* cocos2d_Sprite_createWithSpriteFrame(cocos2d::SpriteFrame*) */

Sprite * cocos2d_Sprite_createWithSpriteFrame(SpriteFrame *param_1)

{
  Sprite *self;
  ulong uVar1;
  
  self = (Sprite *)(lift_new(0x4e0));
  if (self != (Sprite *)0x0) {
                    /* try { // try from 0081485c to 00814863 has its CatchHandler @ 008148b0 */
    cocos2d_Sprite_Sprite(self);
    if ((param_1 == (SpriteFrame *)0x0) ||
       (uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5d8), self,param_1), (uVar1 & 1) == 0)) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (Sprite *)0x0;
    }
    else {
      cocos2d_Ref_autorelease((Ref *)self);
    }
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_Sprite_createWithSpriteFrame(0x714834UL, (void *)static_cast<Sprite * (*)(SpriteFrame *)>(&cocos2d_Sprite_createWithSpriteFrame));
