#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender @ 0x6f685c

void Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender(void)

{
  long *plVar1;
  
  plVar1 = (long *)cocos2d_Director_getInstance();
                    /* WARNING: Could not recover jumptable at 0x006f6874. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar1 + 0x30), (void *)plVar1);
  return;
}


static lift_fn_register lift_reg_Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender(0x5f685cUL, (void *)static_cast<void (*)()>(&Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender));
