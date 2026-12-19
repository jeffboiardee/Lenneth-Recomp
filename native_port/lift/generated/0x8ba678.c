#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x8ba678

/* cocos2d_AnimationCache_destroyInstance() */

void cocos2d_AnimationCache_destroyInstance(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_sharedAnimationCache_00bc4880, 0, 8);
  if (*(Ref **)lift_load(&PTR_s_sharedAnimationCache_00bc4880, 0, 8) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)lift_load(&PTR_s_sharedAnimationCache_00bc4880, 0, 8));
    *(undefined8 *)puVar1 = 0;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_AnimationCache_destroyInstance(0x7ba678UL, (void *)static_cast<void (*)()>(&cocos2d_AnimationCache_destroyInstance));
