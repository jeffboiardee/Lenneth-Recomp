#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertToWindowSpace @ 0x802828

/* cocos2d_Node_convertToWindowSpace(cocos2d::Vec2 const&) const */

void cocos2d_Node_convertToWindowSpace(Vec2 *param_1)

{
  long lVar1;
  Vec2 *in_x1;
  alignas(8) unsigned char aVStack_40[0x8];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_Node_convertToWorldSpace((Node *)param_1,in_x1);
                    /* try { // try from 0080285c to 00802867 has its CatchHandler @ 00802890 */
  cocos2d_Director_convertToUI(*(Director **)(((unsigned char *)param_1) + 0x180),(Vec2 *)aVStack_40);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_convertToWindowSpace(0x702828UL, (void *)static_cast<void (*)(Vec2 *)>(&cocos2d_Node_convertToWindowSpace));
