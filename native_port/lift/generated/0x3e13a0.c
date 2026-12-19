#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// worldToNodeTransform @ 0x3e13a0

/* cocos2d_Node_worldToNodeTransform() const */

void __thiscall cocos2d_Node_worldToNodeTransform(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e13a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x440), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_worldToNodeTransform(0x2e13a0UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_worldToNodeTransform));
