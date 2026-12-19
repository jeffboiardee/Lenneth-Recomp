#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addPosition @ 0x4ac538

/* FLabel_addPosition(float, float) */

void __thiscall FLabel_addPosition(FLabel *self,float param_1,float param_2)

{
  FLabel_setPositionFunc(self,*(float *)(((unsigned char *)self) + 0x58) + param_1,*(float *)(((unsigned char *)self) + 0x5c) + param_2,true);
  return;
}


static lift_fn_register lift_reg_FLabel_addPosition(0x3ac538UL, (void *)static_cast<void (*)(FLabel *, float, float)>(&FLabel_addPosition));
