#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCenterXYWH @ 0x4b9510

/* CommonDialogWindowBase_setCenterXYWH(float, float, float, float) */

void __thiscall
CommonDialogWindowBase_setCenterXYWH(CommonDialogWindowBase *self,float param_1,float param_2,float param_3,float param_4)

{
  *(float *)(((unsigned char *)self) + 0x20) = param_1;
  *(float *)(((unsigned char *)self) + 0x24) = param_2;
  *(float *)(((unsigned char *)self) + 0x30) = param_3;
  *(float *)(((unsigned char *)self) + 0x34) = param_4;
  if (param_4 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_setCenterXYWH(0x3b9510UL, (void *)static_cast<void (*)(CommonDialogWindowBase *, float, float, float, float)>(&CommonDialogWindowBase_setCenterXYWH));
