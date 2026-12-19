#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPositionX @ 0x7ff2f0

/* cocos2d_Node_setPositionX(float) */

void __thiscall cocos2d_Node_setPositionX(Node *self,float param_1)

{
                    /* WARNING: Could not recover jumptable at 0x007ff2fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0xb8), param_1,*(undefined4 *)(((unsigned char *)self) + 0x3c));
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setPositionX(0x6ff2f0UL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setPositionX));
