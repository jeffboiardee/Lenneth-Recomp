#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Size @ 0x3d75f0

void __thiscall thunk_0x3d75f0(Size *self,Size *param_1)

{
  lift_icall((void *)&PTR_Size_00bbf388, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d75f0(0x2d75f0UL, (void *)static_cast<void (*)(Size *, Size *)>(&thunk_0x3d75f0));
