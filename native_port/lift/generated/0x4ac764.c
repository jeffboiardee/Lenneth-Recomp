#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSize @ 0x4ac764

/* FLabel_setSize(float, float, bool) */

void __thiscall FLabel_setSize(FLabel *self,float param_1,float param_2,bool param_3)

{
  FLabel_setSizeFunc(self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_FLabel_setSize(0x3ac764UL, (void *)static_cast<void (*)(FLabel *, float, float, bool)>(&FLabel_setSize));
