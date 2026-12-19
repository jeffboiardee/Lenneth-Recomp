#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getRotationX @ 0x3e12d4

/* cocos2d_Node_getRotationX() const */

void __thiscall cocos2d_Node_getRotationX(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e12dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1b0), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getRotationX(0x2e12d4UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getRotationX));
