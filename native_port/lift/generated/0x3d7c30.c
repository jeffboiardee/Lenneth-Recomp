#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4F @ 0x3d7c30

void __thiscall
thunk_0x3d7c30(Color4F *self,float param_1,float param_2,float param_3,float param_4)

{
  lift_icall((void *)&PTR_Color4F_00bbf6a8, self, param_1, param_2, param_3, param_4);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7c30(0x2d7c30UL, (void *)static_cast<void (*)(Color4F *, float, float, float, float)>(&thunk_0x3d7c30));
