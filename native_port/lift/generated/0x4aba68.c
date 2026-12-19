#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSpace @ 0x4aba68

/* FLabel_setSpace(float) */

void __thiscall FLabel_setSpace(FLabel *self,float param_1)

{
  if (*(float *)(((unsigned char *)self) + 0x44) == param_1) {
    return;
  }
  *(float *)(((unsigned char *)self) + 0x44) = param_1;
  FLabel_setPositionFunc(self,*(float *)(((unsigned char *)self) + 0x58),*(float *)(((unsigned char *)self) + 0x5c),true);
  return;
}


static lift_fn_register lift_reg_FLabel_setSpace(0x3aba68UL, (void *)static_cast<void (*)(FLabel *, float)>(&FLabel_setSpace));
