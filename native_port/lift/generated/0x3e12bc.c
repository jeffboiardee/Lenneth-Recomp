#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getVertexZ @ 0x3e12bc

/* cocos2d_Node_getVertexZ() const */

void __thiscall cocos2d_Node_getVertexZ(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e12c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x108), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getVertexZ(0x2e12bcUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getVertexZ));
