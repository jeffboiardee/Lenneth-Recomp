#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CommonDialogTextDisp @ 0x4bae00

/* CommonDialogTextDisp_CommonDialogTextDisp(CommonDialogWindowBase&) */

void __thiscall
CommonDialogTextDisp_CommonDialogTextDisp(CommonDialogTextDisp *self,CommonDialogWindowBase *param_1)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc20c0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(CommonDialogWindowBase **)(((unsigned char *)self) + 8) = param_1;
  *(undefined8 *)(((unsigned char *)self) + 0x45) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x3d) = 0;
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_CommonDialogTextDisp(0x3bae00UL, (void *)static_cast<void (*)(CommonDialogTextDisp *, CommonDialogWindowBase *)>(&CommonDialogTextDisp_CommonDialogTextDisp));
