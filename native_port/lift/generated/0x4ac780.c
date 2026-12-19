#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScaleY @ 0x4ac780

/* FLabel_setScaleY(float) */

void __thiscall FLabel_setScaleY(FLabel *self,float param_1)

{
  FLabel_setScaleFunc(self,*(float *)(((unsigned char *)self) + 0x48),param_1,false);
  return;
}


static lift_fn_register lift_reg_FLabel_setScaleY(0x3ac780UL, (void *)static_cast<void (*)(FLabel *, float)>(&FLabel_setScaleY));
