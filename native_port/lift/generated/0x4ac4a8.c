#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPositionX @ 0x4ac4a8

/* FLabel_setPositionX(float) */

void __thiscall FLabel_setPositionX(FLabel *self,float param_1)

{
  if (*(float *)(((unsigned char *)self) + 0x58) == param_1) {
    return;
  }
  *(float *)(((unsigned char *)self) + 0x58) = param_1;
  FLabel_setPositionFunc(self,param_1,*(float *)(((unsigned char *)self) + 0x5c),true);
  return;
}


static lift_fn_register lift_reg_FLabel_setPositionX(0x3ac4a8UL, (void *)static_cast<void (*)(FLabel *, float)>(&FLabel_setPositionX));
