#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getWorldToNodeAffineTransform @ 0x802510

/* cocos2d_Node_getWorldToNodeAffineTransform() const */

void __thiscall cocos2d_Node_getWorldToNodeAffineTransform(Node *self)

{
  long lVar1;
  AffineTransform *extraout_x1;
  cocos2d acStack_40 [24];
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x428), acStack_40);
  cocos2d_AffineTransformInvert(acStack_40,extraout_x1);
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getWorldToNodeAffineTransform(0x702510UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getWorldToNodeAffineTransform));
