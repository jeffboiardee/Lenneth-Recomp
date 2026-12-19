#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPositionY @ 0x4ac4ec

/* FLabel_setPositionY(float) */

void __thiscall FLabel_setPositionY(FLabel *self,float param_1)

{
  if (*(float *)(((unsigned char *)self) + 0x5c) == param_1) {
    return;
  }
  *(float *)(((unsigned char *)self) + 0x5c) = param_1;
  FLabel_setPositionFunc(self,*(float *)(((unsigned char *)self) + 0x58),param_1,true);
  return;
}


static lift_fn_register lift_reg_FLabel_setPositionY(0x3ac4ecUL, (void *)static_cast<void (*)(FLabel *, float)>(&FLabel_setPositionY));
