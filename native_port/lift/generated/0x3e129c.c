#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getZOrder @ 0x3e129c

/* cocos2d_Node_getZOrder() const */

void __thiscall cocos2d_Node_getZOrder(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e12a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x30), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getZOrder(0x2e129cUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getZOrder));
