#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithSpriteFrameName @ 0x814c7c

/* cocos2d_Sprite_initWithSpriteFrameName(lift_string const&) */

undefined8 __thiscall cocos2d_Sprite_initWithSpriteFrameName(Sprite *self,void *param_1)

{
  ulong uVar1;
  alignas(8) unsigned char bVar2[0x18];
  SpriteFrameCache *this_00;
  undefined8 uVar3;
  void *pbVar4;
  
  lift_store(&bVar2, (uint64_t)(*(uint64_t *)param_1));
  uVar1 = (ulong)((byte)lift_load(&bVar2, 0, 1) >> 1);
  if (((byte)lift_load(&bVar2, 0, 1) & 1) != 0) {
    uVar1 = *(ulong *)((char *)param_1 + 8);
  }
  if (uVar1 == 0) {
    return 0;
  }
  if ((lift_string *)
      (((unsigned char *)self) + 0x4b8) !=
      (lift_string *)param_1) {
    pbVar4 = (void *)(*(void **)((char *)param_1 + 0x10));
    if (((byte)lift_load(&bVar2, 0, 1) & 1) == 0) {
      pbVar4 = (void *)((char *)param_1 + 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x4b8),(char *)pbVar4,uVar1);
  }
  *(undefined4 *)(((unsigned char *)self) + 0x4d0) = 1;
  this_00 = (SpriteFrameCache *)cocos2d_SpriteFrameCache_getInstance();
  uVar3 = (decltype(uVar3))cocos2d_SpriteFrameCache_getSpriteFrameByName(this_00,param_1);
                    /* WARNING: Could not recover jumptable at 0x00814cf0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar3 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5d8), self,uVar3);
  return uVar3;
}


static lift_fn_register lift_reg_cocos2d_Sprite_initWithSpriteFrameName(0x714c7cUL, (void *)static_cast<undefined8 (*)(Sprite *, void *)>(&cocos2d_Sprite_initWithSpriteFrameName));
