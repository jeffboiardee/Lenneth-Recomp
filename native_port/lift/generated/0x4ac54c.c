#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addPositionX @ 0x4ac54c

/* FLabel_addPositionX(float) */

void __thiscall FLabel_addPositionX(FLabel *self,float param_1)

{
  float fVar1;
  
  fVar1 = *(float *)(((unsigned char *)self) + 0x58);
  *(float *)(((unsigned char *)self) + 0x58) = fVar1 + param_1;
  FLabel_setPositionFunc(self,fVar1 + param_1,*(float *)(((unsigned char *)self) + 0x5c),true);
  return;
}


static lift_fn_register lift_reg_FLabel_addPositionX(0x3ac54cUL, (void *)static_cast<void (*)(FLabel *, float)>(&FLabel_addPositionX));
