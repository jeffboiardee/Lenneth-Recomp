#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// open @ 0x4bc320

/* CommonDialog_open(int) */

void __thiscall CommonDialog_open(CommonDialog *self,int param_1)

{
  if (((unsigned char *)self)[0x269] == (unsigned char)0x0) {
    CommonDialogWindowBase_open((CommonDialogWindowBase *)self,param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x28), *(long **)(((unsigned char *)self) + 0x260),param_1);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x252) = 0x1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x269) = 0x1;
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_open(0x3bc320UL, (void *)static_cast<void (*)(CommonDialog *, int)>(&CommonDialog_open));
