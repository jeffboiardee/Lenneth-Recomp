#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setRotationY @ 0x3e12e0

/* cocos2d_Node_setRotationY(float) */

void __thiscall cocos2d_Node_setRotationY(Node *self,float param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003e12e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1c0), self);
  return;
}

static lift_fn_register lift_reg_cocos2d_Node_setRotationY_2e12e0(0x2e12e0UL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setRotationY));
