#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Value @ 0x3d63d0

void __thiscall thunk_0x3d63d0(Value *self,bool param_1)

{
  lift_icall((void *)&PTR_Value_00bbea78, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d63d0(0x2d63d0UL, (void *)static_cast<void (*)(Value *, bool)>(&thunk_0x3d63d0));
