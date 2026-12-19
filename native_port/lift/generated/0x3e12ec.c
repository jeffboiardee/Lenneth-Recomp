#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getRotationY @ 0x3e12ec

/* cocos2d_Node_getRotationY() const */

void __thiscall cocos2d_Node_getRotationY(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e12f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1d0), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getRotationY(0x2e12ecUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getRotationY));
