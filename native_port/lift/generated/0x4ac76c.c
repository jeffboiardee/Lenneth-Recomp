#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScaleX @ 0x4ac76c

/* FLabel_setScaleX(float) */

void __thiscall FLabel_setScaleX(FLabel *self,float param_1)

{
  FLabel_setScaleFunc(self,param_1,*(float *)(((unsigned char *)self) + 0x4c),false);
  return;
}


static lift_fn_register lift_reg_FLabel_setScaleX(0x3ac76cUL, (void *)static_cast<void (*)(FLabel *, float)>(&FLabel_setScaleX));
