#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addCloseButton @ 0x4bcbc8

/* CommonDialog_addCloseButton(int) */

void __thiscall CommonDialog_addCloseButton(CommonDialog *self,int param_1)

{
  CommonDialogButtons_addButtonOne((CommonDialogButtons *)(((unsigned char *)self) + 0x1a0),"CLOSE",param_1,
             *(float *)(((unsigned char *)self) + 0x20) + *(float *)(((unsigned char *)self) + 0x30) * 0.5,
             *(float *)(((unsigned char *)self) + 0x24) - *(float *)(((unsigned char *)self) + 0x34) * 0.5,10,false);
  return;
}


static lift_fn_register lift_reg_CommonDialog_addCloseButton(0x3bcbc8UL, (void *)static_cast<void (*)(CommonDialog *, int)>(&CommonDialog_addCloseButton));
