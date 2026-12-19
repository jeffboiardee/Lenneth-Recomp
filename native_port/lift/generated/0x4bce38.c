#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createBackGround @ 0x4bce38

/* CommonDialog_createBackGround() */

void __thiscall CommonDialog_createBackGround(CommonDialog *self)

{
  long lVar1;
  long *plVar2;
    alignas(8) unsigned char frame_40[0x18];
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  if (((unsigned char *)self)[0x2e0] == (unsigned char)0x0) {
    lift_string_lift_string(((lift_string *)frame_40),"ssbp/dlg_back.png");
                    /* try { // try from 004bce70 to 004bce77 has its CatchHandler @ 004bcf44 */
    plVar2 = (long *)cocos2d_Sprite_create((void *)((lift_string *)frame_40));
    *(long **)(((unsigned char *)self) + 0x2d8) = plVar2;
    if (((byte)((unsigned char *)frame_40)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_40 + 0x10))));
      plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x2d8));
    }
    lift_icall((void *)(*plVar2 + 0x138), plVar2,lift_load(&PTR_ANCHOR_MIDDLE_00bc3c98, 0, 8));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d8) + 0x90), *(long **)(((unsigned char *)self) + 0x2d8), lift_f32(0x40a00000),lift_f32(0x40340000));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d8) + 0xb8), *(long **)(((unsigned char *)self) + 0x2d8), lift_f32(0x44200000),lift_f32(0x43b40000));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2d8) + 0x480), *(long **)(((unsigned char *)self) + 0x2d8),0xb2);
    cocos2d_Node_scheduleUpdate(*(Node **)(((unsigned char *)self) + 0x2d8));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x2e8) + 0x200), *(long **)(((unsigned char *)self) + 0x2e8),*(undefined8 *)(((unsigned char *)self) + 0x2d8),*(int *)(((unsigned char *)self) + 0x2e4) + -1);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2d0) = 0x1;
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createBackGround(0x3bce38UL, (void *)static_cast<void (*)(CommonDialog *)>(&CommonDialog_createBackGround));
