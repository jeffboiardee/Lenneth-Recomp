#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScale @ 0x4ac778

/* FLabel_setScale(float, float, bool) */

void __thiscall FLabel_setScale(FLabel *self,float param_1,float param_2,bool param_3)

{
  FLabel_setScaleFunc(self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_FLabel_setScale(0x3ac778UL, (void *)static_cast<void (*)(FLabel *, float, float, bool)>(&FLabel_setScale));
