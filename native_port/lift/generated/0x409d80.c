#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setStartFrameToLabelName @ 0x409d80

/* ss_Player_setStartFrameToLabelName(char*) */

void __thiscall ss_Player_setStartFrameToLabelName(Player *self,char *param_1)

{
  int iVar1;
  
  iVar1 = ss_Player_getLabelToFrame(self,param_1);
  *(int *)(((unsigned char *)self) + 0x17c0) = iVar1;
  if ((int)*(float *)(((unsigned char *)self) + 0x544) < iVar1) {
    *(float *)(((unsigned char *)self) + 0x544) = (float)iVar1;
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setStartFrameToLabelName(0x309d80UL, (void *)static_cast<void (*)(Player *, char *)>(&ss_Player_setStartFrameToLabelName));
