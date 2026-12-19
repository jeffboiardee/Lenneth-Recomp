#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// parentToNodeTransform @ 0x3e1388

/* cocos2d_Node_parentToNodeTransform() const */

void __thiscall cocos2d_Node_parentToNodeTransform(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e1390. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x410), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_parentToNodeTransform(0x2e1388UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_parentToNodeTransform));
