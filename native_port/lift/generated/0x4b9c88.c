#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// close @ 0x4b9c88

/* CommonDialogWindowBase_close(int) */

void __thiscall CommonDialogWindowBase_close(CommonDialogWindowBase *self,int param_1)

{
  *(undefined4 *)self = 4;
  *(int *)(((unsigned char *)self) + 0x3c) = param_1;
  *(undefined4 *)(((unsigned char *)self) + 0x40) = 0;
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_close(0x3b9c88UL, (void *)static_cast<void (*)(CommonDialogWindowBase *, int)>(&CommonDialogWindowBase_close));
