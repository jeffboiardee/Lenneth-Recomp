#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithSpriteFrame @ 0x814d04

/* cocos2d_Sprite_initWithSpriteFrame(cocos2d::SpriteFrame*) */

uint __thiscall cocos2d_Sprite_initWithSpriteFrame(Sprite *self,SpriteFrame *param_1)

{
  uint uVar1;
  undefined8 uVar2;
  
  if (param_1 == (SpriteFrame *)0x0) {
    return 0;
  }
  uVar2 = (decltype(uVar2))cocos2d_SpriteFrame_getTexture(param_1);
  uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5c8), self,uVar2,((unsigned char *)param_1) + 0x44);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x560), self,param_1);
  return uVar1 & 1;
}


static lift_fn_register lift_reg_cocos2d_Sprite_initWithSpriteFrame(0x714d04UL, (void *)static_cast<uint (*)(Sprite *, SpriteFrame *)>(&cocos2d_Sprite_initWithSpriteFrame));
