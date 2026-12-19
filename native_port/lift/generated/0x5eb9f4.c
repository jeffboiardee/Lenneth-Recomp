#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ExplanationBoxOut @ 0x5eb9f4

/* ExplanationBoxOut(unsigned long*, PS1_RECT*) */

undefined8 ExplanationBoxOut(ulong *param_1,PS1_RECT *param_2)

{
  short sVar1;
  int iVar2;
  short sVar3;
  
  sVar1 = *(short *)param_2;
  iVar2 = (int)sVar1;
  sVar3 = *(short *)(((unsigned char *)param_2) + 4);
  if (sVar1 < 0) {
    sVar3 = sVar3 + sVar1;
    iVar2 = 0;
    *(short *)(((unsigned char *)param_2) + 4) = sVar3;
    *(undefined2 *)param_2 = 0;
  }
  ExplanationBoxOutSmartPhone
            (iVar2,(int)*(short *)(((unsigned char *)param_2) + 2),iVar2 + sVar3,
             (int)*(short *)(((unsigned char *)param_2) + 6) + (int)*(short *)(((unsigned char *)param_2) + 2));
  return 1;
}


static lift_fn_register lift_reg_ExplanationBoxOut(0x4eb9f4UL, (void *)static_cast<undefined8 (*)(ulong *, PS1_RECT *)>(&ExplanationBoxOut));
