#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// scheduleUpdateWithPriorityLua @ 0x8017e4

/* cocos2d_Node_scheduleUpdateWithPriorityLua(int, int) */

void __thiscall cocos2d_Node_scheduleUpdateWithPriorityLua(Node *self,int param_1,int param_2)

{
  long lVar1;
  code *pcVar2;
    alignas(8) unsigned char frame_70[0x28];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_Scheduler_unscheduleUpdate(*(Scheduler **)(((unsigned char *)self) + 0x1c8),self);
  (*((undefined **)((char *)frame_70 + 0x0))) = (*(unsigned char **)&PTR_vtable_00bc0218) + 0x10;
  (*((Node **)((char *)frame_70 + 0x8))) = self;
  (*((long **)((char *)frame_70 + 0x20))) = (long *)((undefined **)((char *)frame_70 + 0x0));
                    /* try { // try from 00801840 to 0080184f has its CatchHandler @ 008018a0 */
  cocos2d_Scheduler_schedulePerFrame(*(Scheduler **)(((unsigned char *)self) + 0x1c8),(function *)((undefined **)((char *)frame_70 + 0x0)),self,param_2,
             ((unsigned char *)self)[0x1e0] == (unsigned char)0x0);
  if (((undefined **)((char *)frame_70 + 0x0)) == (undefined **)(*((long **)((char *)frame_70 + 0x20)))) {
    pcVar2 = (code *)(*(void **)(*((unsigned char *)(*((long **)((char *)frame_70 + 0x20)))) + 0x20));
  }
  else {
    if ((*((long **)((char *)frame_70 + 0x20))) == (long *)0x0) goto LAB_00801878;
    pcVar2 = (code *)(*(void **)(*((unsigned char *)(*((long **)((char *)frame_70 + 0x20)))) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar2));
LAB_00801878:
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_scheduleUpdateWithPriorityLua(0x7017e4UL, (void *)static_cast<void (*)(Node *, int, int)>(&cocos2d_Node_scheduleUpdateWithPriorityLua));
