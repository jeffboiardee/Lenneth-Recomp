#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnSurfaceChanged @ 0x6f57f4

void Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnSurfaceChanged
               (undefined8 param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
  long *plVar1;
  
  plVar1 = (long *)cocos2d_Application_getInstance();
                    /* WARNING: Could not recover jumptable at 0x006f5824. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar1 + 0x60), plVar1,param_3,param_4);
  return;
}


static lift_fn_register lift_reg_Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnSurfaceChanged(0x5f57f4UL, (void *)static_cast<void (*)(undefined8, undefined8, undefined4, undefined4)>(&Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnSurfaceChanged));
