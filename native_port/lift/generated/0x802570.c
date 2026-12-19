#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getWorldToNodeTransform @ 0x802570

/* cocos2d_Node_getWorldToNodeTransform() const */

void __thiscall cocos2d_Node_getWorldToNodeTransform(Node *self)

{
  long lVar1;
  alignas(8) unsigned char aMStack_68[0x40];
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x420), (Mat4 *)aMStack_68);
                    /* try { // try from 008025a0 to 008025ab has its CatchHandler @ 008025d8 */
  cocos2d_Mat4_getInversed((Mat4 *)aMStack_68);
  cocos2d_Mat4_dtor((Mat4 *)aMStack_68);
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getWorldToNodeTransform(0x702570UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getWorldToNodeTransform));
