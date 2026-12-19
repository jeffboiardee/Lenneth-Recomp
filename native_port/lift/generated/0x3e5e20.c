#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// BindBox @ 0x3e5e20

/* CSprSSBP_StInfoSSAE_BindBox(int, int, int, int, int, int) */

void __thiscall
CSprSSBP_StInfoSSAE_BindBox(StInfoSSAE *self,int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  long lVar1;
  undefined *puVar2;
  long *plVar3;
  alignas(8) unsigned char aRStack_78[0x10];
  long local_68;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_game_layer_00bc4868, 0, 8);
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x3100) != 0) {
    lift_icall((void *)(**(long **)(*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x270), *(long **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),*(long *)(((unsigned char *)self) + 0x3100),1);
  }
  plVar3 = (long *)cocos2d_Sprite_create();
  cocos2d_Rect_Rect((Rect *)aRStack_78,(float)param_1,(float)param_2,(float)param_3,(float)param_4);
                    /* try { // try from 003e5eb4 to 003e5ebf has its CatchHandler @ 003e5f68 */
  lift_icall((void *)(*plVar3 + 0x540), plVar3,aRStack_78);
  cocos2d_Color3B_Color3B((Color3B *)aRStack_78,(uchar)((uint)param_5 >> 0x10),(uchar)((uint)param_5 >> 8),
             (uchar)param_5);
  lift_icall((void *)(*plVar3 + 0x4b0), plVar3,aRStack_78);
  if (param_3 < 0) {
    param_3 = param_3 + 1;
  }
  if (param_4 < 0) {
    param_4 = param_4 + 1;
  }
  lift_icall((void *)(*plVar3 + 0xb8), (float)(param_1 + (param_3 >> 1)),(float)(param_2 + (param_4 >> 1)),plVar3);
  *(long **)(((unsigned char *)self) + 0x3100) = plVar3;
  lift_icall((void *)(**(long **)puVar2 + 0x200), *(long **)puVar2,plVar3,param_6);
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_BindBox(0x2e5e20UL, (void *)static_cast<void (*)(StInfoSSAE *, int, int, int, int, int, int)>(&CSprSSBP_StInfoSSAE_BindBox));
