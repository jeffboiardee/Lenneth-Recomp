#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPositionY @ 0x7ff308

/* cocos2d_Node_setPositionY(float) */

void __thiscall cocos2d_Node_setPositionY(Node *self,float param_1)

{
  undefined4 in_register_00005004;
  
                    /* WARNING: Could not recover jumptable at 0x007ff320. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0xb8), *(undefined4 *)(((unsigned char *)self) + 0x38),CONCAT44(in_register_00005004,param_1));
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setPositionY(0x6ff308UL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setPositionY));
