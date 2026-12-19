#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addPositionY @ 0x4ac560

/* FLabel_addPositionY(float) */

void __thiscall FLabel_addPositionY(FLabel *self,float param_1)

{
  float fVar1;
  
  fVar1 = *(float *)(((unsigned char *)self) + 0x5c);
  *(float *)(((unsigned char *)self) + 0x5c) = fVar1 + param_1;
  FLabel_setPositionFunc(self,*(float *)(((unsigned char *)self) + 0x58),fVar1 + param_1,true);
  return;
}


static lift_fn_register lift_reg_FLabel_addPositionY(0x3ac560UL, (void *)static_cast<void (*)(FLabel *, float)>(&FLabel_addPositionY));
