#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSize @ 0x4ac680

/* FLabel_setSize(float) */

void __thiscall FLabel_setSize(FLabel *self,float param_1)

{
  FLabel_setSizeFunc(self,param_1,param_1,false);
  return;
}


static lift_fn_register lift_reg_FLabel_setSize(0x3ac680UL, (void *)static_cast<void (*)(FLabel *, float)>(&FLabel_setSize));
