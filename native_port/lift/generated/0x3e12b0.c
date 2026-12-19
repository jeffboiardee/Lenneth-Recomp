#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVertexZ @ 0x3e12b0

/* cocos2d_Node_setVertexZ(float) */

void __thiscall cocos2d_Node_setVertexZ(Node *self,float param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003e12b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0xf8), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setVertexZ(0x2e12b0UL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setVertexZ));
