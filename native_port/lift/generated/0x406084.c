#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// play @ 0x406084

/* ss_Player_play(lift_string const&, lift_string const&, int, int) */

void __thiscall
ss_Player_play(Player *self,void *param_1,void *param_2,int param_3,int param_4)

{
  long lVar1;
  void *pbVar2;
  void *pbVar3;
  alignas(8) unsigned char local_50[0x10];
  void *local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  pbVar2 = (void *)(*(void **)((char *)param_1 + 0x10));
  pbVar3 = (void *)(*(void **)((char *)param_2 + 0x10));
  if (((byte)*(byte *)param_1 & 1) == 0) {
    pbVar2 = (void *)((char *)param_1 + 1);
  }
  if (((byte)*(byte *)param_2 & 1) == 0) {
    pbVar3 = (void *)((char *)param_2 + 1);
  }
  cocos2d_StringUtils_format("%s/%s",local_50,pbVar2,pbVar3);
                    /* try { // try from 004060e0 to 004060f3 has its CatchHandler @ 0040612c */
  ss_Player_play(self,local_50,param_3,param_4);
  if (((byte)(uintptr_t)local_50[0] & 1) != 0) {
    lift_delete(local_40);
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_play(0x306084UL, (void *)static_cast<void (*)(Player *, void *, void *, int, int)>(&ss_Player_play));
