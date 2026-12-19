#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Value @ 0x3d16c0

void __thiscall thunk_0x3d16c0(Value *self,int param_1)

{
  lift_icall((void *)&PTR_Value_00bbc3f0, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d16c0(0x2d16c0UL, (void *)static_cast<void (*)(Value *, int)>(&thunk_0x3d16c0));
