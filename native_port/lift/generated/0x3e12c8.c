#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setRotationX @ 0x3e12c8

/* cocos2d_Node_setRotationX(float) */

void __thiscall cocos2d_Node_setRotationX(Node *self,float param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003e12d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1a0), self);
  return;
}


