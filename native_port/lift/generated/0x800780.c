#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addChild @ 0x800780

/* cocos2d_Node_addChild(cocos2d::Node*, int, int) */

void __thiscall cocos2d_Node_addChild(Node *self,Node *param_1,int param_2,int param_3)

{
  long lVar1;
    alignas(8) unsigned char frame_60[0x18];
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  lift_string_lift_string(((lift_string *)frame_60),"");
                    /* try { // try from 008007c4 to 008007df has its CatchHandler @ 0080081c */
  cocos2d_Node_addChildHelper(self,param_1,param_2,param_3,(void *)((lift_string *)frame_60),true);
  if (((byte)((unsigned char *)frame_60)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_60 + 0x10))));
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_Node_addChild_700780(0x700780UL, (void *)static_cast<void (*)(Node *, Node *, int, int)>(&cocos2d_Node_addChild));
