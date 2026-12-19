#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// nodeToParentTransform @ 0x3e137c

/* cocos2d_Node_nodeToParentTransform() const */

void __thiscall cocos2d_Node_nodeToParentTransform(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e1384. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3e0), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_nodeToParentTransform(0x2e137cUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_nodeToParentTransform));
