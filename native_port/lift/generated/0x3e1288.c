#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setZOrder @ 0x3e1288

/* cocos2d_Node_setZOrder(int) */

void cocos2d_Node_setZOrder(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003e1290. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)(ulong)(uint)param_1 + 0x18));
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setZOrder(0x2e1288UL, (void *)static_cast<void (*)(int)>(&cocos2d_Node_setZOrder));
