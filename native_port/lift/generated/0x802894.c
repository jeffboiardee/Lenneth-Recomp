#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertTouchToNodeSpace @ 0x802894

/* cocos2d_Node_convertTouchToNodeSpace(cocos2d::Touch*) const */

void __thiscall cocos2d_Node_convertTouchToNodeSpace(Node *self,Touch *param_1)

{
  long lVar1;
  alignas(8) unsigned char aVStack_40[0x8];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_Touch_getLocation(param_1);
                    /* try { // try from 008028c8 to 008028d7 has its CatchHandler @ 00802900 */
  cocos2d_Node_convertToNodeSpace(self,(Vec2 *)aVStack_40);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_convertTouchToNodeSpace(0x702894UL, (void *)static_cast<void (*)(Node *, Touch *)>(&cocos2d_Node_convertTouchToNodeSpace));
