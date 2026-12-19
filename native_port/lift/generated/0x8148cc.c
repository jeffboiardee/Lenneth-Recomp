#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createWithSpriteFrameName @ 0x8148cc

/* cocos2d_Sprite_createWithSpriteFrameName(lift_string const&) */

Sprite * cocos2d_Sprite_createWithSpriteFrameName(void *param_1)

{
  SpriteFrameCache *self;
  long lVar1;
  Sprite *this_00;
  ulong uVar2;
  
  self = (SpriteFrameCache *)cocos2d_SpriteFrameCache_getInstance();
  lVar1 = (decltype(lVar1))cocos2d_SpriteFrameCache_getSpriteFrameByName(self,param_1);
  this_00 = (Sprite *)(lift_new(0x4e0));
  if (this_00 != (Sprite *)0x0) {
                    /* try { // try from 00814904 to 0081490b has its CatchHandler @ 00814958 */
    cocos2d_Sprite_Sprite(this_00);
    if ((lVar1 == 0) ||
       (uVar2 = lift_icall((void *)(*(long *)((unsigned char *)this_00) + 0x5d8), this_00,lVar1), (uVar2 & 1) == 0)) {
      lift_icall((void *)(*(long *)((unsigned char *)this_00) + 8), this_00);
      this_00 = (Sprite *)0x0;
    }
    else {
      cocos2d_Ref_autorelease((Ref *)this_00);
    }
  }
  return this_00;
}


static lift_fn_register lift_reg_cocos2d_Sprite_createWithSpriteFrameName(0x7148ccUL, (void *)static_cast<Sprite * (*)(void *)>(&cocos2d_Sprite_createWithSpriteFrameName));
