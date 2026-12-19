#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setEndFrameToLabelName @ 0x409dbc

/* ss_Player_setEndFrameToLabelName(char*) */

void __thiscall ss_Player_setEndFrameToLabelName(Player *self,char *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = ss_Player_getLabelToFrame(self,param_1);
  iVar1 = iVar2 + 1;
  if (iVar2 == -1) {
    iVar1 = -1;
  }
  *(int *)(((unsigned char *)self) + 0x17c4) = iVar1;
  return;
}


static lift_fn_register lift_reg_ss_Player_setEndFrameToLabelName(0x309dbcUL, (void *)static_cast<void (*)(Player *, char *)>(&ss_Player_setEndFrameToLabelName));
