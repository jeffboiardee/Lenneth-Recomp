#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Size @ 0x3bf060

void __thiscall thunk_0x3bf060(Size *self,float param_1,float param_2)

{
  lift_icall((void *)&PTR_Size_00bb30c0, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bf060(0x2bf060UL, (void *)static_cast<void (*)(Size *, float, float)>(&thunk_0x3bf060));
