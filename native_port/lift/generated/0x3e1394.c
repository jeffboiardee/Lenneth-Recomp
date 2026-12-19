#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// nodeToWorldTransform @ 0x3e1394

/* cocos2d_Node_nodeToWorldTransform() const */

void __thiscall cocos2d_Node_nodeToWorldTransform(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e139c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x428), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_nodeToWorldTransform(0x2e1394UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_nodeToWorldTransform));
