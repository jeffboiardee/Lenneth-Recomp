#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// boundingBox @ 0x3e1348

/* cocos2d_Node_boundingBox() const */

void __thiscall cocos2d_Node_boundingBox(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x003e1350. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x360), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_boundingBox(0x2e1348UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_boundingBox));
