#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSpriteFrame @ 0x816844

/* cocos2d_Sprite_setSpriteFrame(lift_string const&) */

void __thiscall cocos2d_Sprite_setSpriteFrame(Sprite *self,void *param_1)

{
  ulong uVar1;
  SpriteFrameCache *this_00;
  undefined8 uVar2;
  
  uVar1 = (ulong)((byte)*(byte *)param_1 >> 1);
  if (((byte)*(byte *)param_1 & 1) != 0) {
    uVar1 = *(ulong *)((char *)param_1 + 8);
  }
  if (uVar1 == 0) {
    return;
  }
  this_00 = (SpriteFrameCache *)cocos2d_SpriteFrameCache_getInstance();
  uVar2 = (decltype(uVar2))cocos2d_SpriteFrameCache_getSpriteFrameByName(this_00,param_1);
                    /* WARNING: Could not recover jumptable at 0x00816894. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x560), self,uVar2);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setSpriteFrame(0x716844UL, (void *)static_cast<void (*)(Sprite *, void *)>(&cocos2d_Sprite_setSpriteFrame));
