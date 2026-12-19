#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPosition @ 0x4ac578

/* FLabel_setPosition(float, float) */

void __thiscall FLabel_setPosition(FLabel *self,float param_1,float param_2)

{
  FLabel_setPositionFunc(self,param_1,param_2,false);
  return;
}


static lift_fn_register lift_reg_FLabel_setPosition(0x3ac578UL, (void *)static_cast<void (*)(FLabel *, float, float)>(&FLabel_setPosition));
