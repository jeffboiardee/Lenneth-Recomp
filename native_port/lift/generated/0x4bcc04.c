#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addOkButton @ 0x4bcc04

/* CommonDialog_addOkButton(int) */

void __thiscall CommonDialog_addOkButton(CommonDialog *self,int param_1)

{
  CommonDialogButtons_addButtonOne((CommonDialogButtons *)(((unsigned char *)self) + 0x1a0),"OK",param_1,
             *(float *)(((unsigned char *)self) + 0x20) + *(float *)(((unsigned char *)self) + 0x30) * 0.0,
             *(float *)(((unsigned char *)self) + 0x24) + *(float *)(((unsigned char *)self) + 0x34) * 0.4,10,false);
  return;
}


static lift_fn_register lift_reg_CommonDialog_addOkButton(0x3bcc04UL, (void *)static_cast<void (*)(CommonDialog *, int)>(&CommonDialog_addOkButton));
