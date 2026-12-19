#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// play @ 0x406148

/* ss_Player_play(lift_string const&, int, int) */

void __thiscall ss_Player_play(Player *self,void *param_1,int param_2,int param_3)

{
  ulong uVar1;
  short sVar2;
  long lVar3;
  void **pp_Var4;
  void *pbVar5;
  long lVar6;
  float fVar7;
  __tree_end_node *local_60 [2];
  void *local_50;
  long local_48;
  
  lVar3 = tpidr_el0;
  local_48 = *(long *)(lVar3 + 0x28);
  pp_Var4 = lift_tree_find_equal(*(void
                         **)(*(long *)(((unsigned char *)self) + 0x4e0) + 0x28),local_60,param_1);
  if (*pp_Var4 == (void *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_003ea158("map::at:  key not found");
  }
  lVar6 = *(long *)((char *)*pp_Var4 + 0x38);
  if (lVar6 == 0) {
    pbVar5 = (void *)(*(void **)((char *)param_1 + 0x10));
    if (((byte)*(byte *)param_1 & 1) == 0) {
      pbVar5 = (void *)((char *)param_1 + 1);
    }
    cocos2d_StringUtils_format("Not found animation > anime=%s",local_60,pbVar5);
    if (((byte)(uintptr_t)local_60[0] & 1) != 0) {
      lift_delete(local_50);
    }
  }
  if ((lift_string *)
      (((unsigned char *)self) + 0x500) !=
      (lift_string *)param_1) {
    uVar1 = *(ulong *)((char *)param_1 + 8);
    pbVar5 = (void *)(*(void **)((char *)param_1 + 0x10));
    if (((byte)*(byte *)param_1 & 1) == 0) {
      pbVar5 = (void *)((char *)param_1 + 1);
      uVar1 = (ulong)((byte)*(byte *)param_1 >> 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x500),(char *)pbVar5,uVar1);
  }
  if (*(long *)(((unsigned char *)self) + 0x518) != lVar6) {
    *(long *)(((unsigned char *)self) + 0x518) = lVar6;
    ss_Player_allocParts(self,(int)*(short *)(*(long *)(lVar6 + 0x38) + 0xc),false);
    ss_Player_setPartsParentage(self);
    lVar6 = *(long *)(((unsigned char *)self) + 0x518);
  }
  fVar7 = (float)param_3;
  *(undefined4 *)(((unsigned char *)self) + 0x548) = 0x3f800000;
  *(int *)(((unsigned char *)self) + 0x54c) = param_2;
  *(float *)(((unsigned char *)self) + 0x544) = fVar7;
  *(undefined8 *)(((unsigned char *)self) + 0x550) = 0x101000100000000;
  *(undefined4 *)(((unsigned char *)self) + 0x55c) = 0xffffffff;
  sVar2 = *(short *)(*(long *)(lVar6 + 0x30) + 0x16);
  *(undefined4 *)(((unsigned char *)self) + 0x17c0) = 0xffffffff;
  *(int *)(((unsigned char *)self) + 6000) = (int)sVar2;
  if ((int)fVar7 < -1) {
    fVar7 = -1.0;
    *(undefined4 *)(((unsigned char *)self) + 0x544) = 0xbf800000;
  }
  *(undefined4 *)(((unsigned char *)self) + 0x17c4) = 0xffffffff;
  ss_Player_setFrame(self,(int)fVar7,0.0);
  if (*(long *)(lVar3 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_play(0x306148UL, (void *)static_cast<void (*)(Player *, void *, int, int)>(&ss_Player_play));
