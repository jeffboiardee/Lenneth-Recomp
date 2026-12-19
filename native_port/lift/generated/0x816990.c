#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDisplayFrameWithAnimationName @ 0x816990

/* cocos2d_Sprite_setDisplayFrameWithAnimationName(lift_string const&, long) */

void __thiscall
cocos2d_Sprite_setDisplayFrameWithAnimationName(Sprite *self,void *param_1,long param_2)

{
  ulong uVar1;
  AnimationCache *this_00;
  long lVar2;
  
  uVar1 = (ulong)((byte)*(byte *)param_1 >> 1);
  if (((byte)*(byte *)param_1 & 1) != 0) {
    uVar1 = *(ulong *)((char *)param_1 + 8);
  }
  if (uVar1 == 0) {
    return;
  }
  this_00 = (AnimationCache *)cocos2d_AnimationCache_getInstance();
  lVar2 = (decltype(lVar2))cocos2d_AnimationCache_getAnimation(this_00,param_1);
                    /* WARNING: Could not recover jumptable at 0x008169f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x560), self,*(undefined8 *)(*(long *)(*(long *)(lVar2 + 0x28) + param_2 * 8) + 0x18));
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setDisplayFrameWithAnimationName(0x716990UL, (void *)static_cast<void (*)(Sprite *, void *, long)>(&cocos2d_Sprite_setDisplayFrameWithAnimationName));
