#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// finalize @ 0x87b168

/* cocos2d_RenderState_finalize() */

void cocos2d_RenderState_finalize(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR__defaultState_00bc15e8, 0, 8);
  if (*(Ref **)lift_load(&PTR__defaultState_00bc15e8, 0, 8) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)lift_load(&PTR__defaultState_00bc15e8, 0, 8));
    *(undefined8 *)puVar1 = 0;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderState_finalize(0x77b168UL, (void *)static_cast<void (*)()>(&cocos2d_RenderState_finalize));
