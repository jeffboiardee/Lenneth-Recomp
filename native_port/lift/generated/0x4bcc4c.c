#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addYesNoButton @ 0x4bcc4c

/* CommonDialog_addYesNoButton(int, int) */

void __thiscall CommonDialog_addYesNoButton(CommonDialog *self,int param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = *(float *)(((unsigned char *)self) + 0x30);
  fVar3 = *(float *)(((unsigned char *)self) + 0x20);
  fVar2 = *(float *)(((unsigned char *)self) + 0x24) + *(float *)(((unsigned char *)self) + 0x34) * 0.4;
  CommonDialogButtons_addButtonOne((CommonDialogButtons *)(((unsigned char *)self) + 0x1a0),"YES",param_1,fVar3 + fVar1 * 0.3,fVar2,10,false)
  ;
  CommonDialogButtons_addButtonOne((CommonDialogButtons *)(((unsigned char *)self) + 0x1a0),"NO",param_2,fVar3 - fVar1 * 0.3,fVar2,10,false);
  return;
}


static lift_fn_register lift_reg_CommonDialog_addYesNoButton(0x3bcc4cUL, (void *)static_cast<void (*)(CommonDialog *, int, int)>(&CommonDialog_addYesNoButton));
