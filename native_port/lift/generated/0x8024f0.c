#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNodeToWorldAffineTransform @ 0x8024f0

/* cocos2d_Node_getNodeToWorldAffineTransform() const */

void __thiscall cocos2d_Node_getNodeToWorldAffineTransform(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x008024fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3f0), self,0);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getNodeToWorldAffineTransform(0x7024f0UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getNodeToWorldAffineTransform));
