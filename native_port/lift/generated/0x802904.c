#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertTouchToNodeSpaceAR @ 0x802904

/* cocos2d_Node_convertTouchToNodeSpaceAR(cocos2d::Touch*) const */

void __thiscall cocos2d_Node_convertTouchToNodeSpaceAR(Node *self,Touch *param_1)

{
  long lVar1;
  undefined8 *in_x8;
  undefined8 local_48;
  alignas(8) unsigned char aVStack_40[0x8];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_Touch_getLocation(param_1);
                    /* try { // try from 00802938 to 00802947 has its CatchHandler @ 00802980 */
  cocos2d_Node_convertToNodeSpace(self,(Vec2 *)aVStack_40);
  *in_x8 = CONCAT44(lift_f32hi((uint64_t)(local_48)) -
                    lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x58))),
                    lift_f32lo((uint64_t)(local_48)) - lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x58)));
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_convertTouchToNodeSpaceAR(0x702904UL, (void *)static_cast<void (*)(Node *, Touch *)>(&cocos2d_Node_convertTouchToNodeSpaceAR));
