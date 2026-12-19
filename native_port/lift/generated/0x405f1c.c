#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// setData @ 0x405f1c

/* ss_Player_setData(lift_string const&) */

void __thiscall ss_Player_setData(Player *self,void *param_1)

{
  void
  *this_00;
  ulong uVar1;
  long lVar2;
  long lVar3;
  void **pp_Var4;
  void *pbVar5;
  long lVar6;
  __tree_end_node *local_60 [2];
  void *local_50;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  lVar6 = *(long *)(((unsigned char *)self) + 0x4d8);
  this_00 = (void
             *)(lVar6 + 0x10);
  lVar3 = lift_tree_find(this_00,param_1);
  if (lVar6 + 0x18 == lVar3) {
    lVar3 = 0;
  }
  else {
    pp_Var4 = lift_tree_find_equal(this_00,local_60,param_1);
    if (*pp_Var4 == (void *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("map::at:  key not found");
    }
    lVar3 = *(long *)((char *)*pp_Var4 + 0x38);
  }
  if ((lift_string *)
      (((unsigned char *)self) + 0x4e8) !=
      (lift_string *)param_1) {
    uVar1 = *(ulong *)((char *)param_1 + 8);
    pbVar5 = (void *)(*(void **)((char *)param_1 + 0x10));
    if (((byte)*(byte *)param_1 & 1) == 0) {
      pbVar5 = (void *)((char *)param_1 + 1);
      uVar1 = (ulong)((byte)*(byte *)param_1 >> 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x4e8),(char *)pbVar5,uVar1);
  }
  if (lVar3 == 0) {
    pbVar5 = (void *)(*(void **)((char *)param_1 + 0x10));
    if (((byte)*(byte *)param_1 & 1) == 0) {
      pbVar5 = (void *)((char *)param_1 + 1);
    }
    cocos2d_StringUtils_format("Not found data > %s",local_60,pbVar5);
    if (((byte)(uintptr_t)local_60[0] & 1) != 0) {
      lift_delete(local_50);
    }
  }
  if (*(long *)(((unsigned char *)self) + 0x4e0) != lVar3) {
    *(long *)(((unsigned char *)self) + 0x4e0) = lVar3;
  }
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setData(0x305f1cUL, (void *)static_cast<void (*)(Player *, void *)>(&ss_Player_setData));
