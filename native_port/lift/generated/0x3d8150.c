#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCullFace @ 0x3d8150

void __thiscall thunk_0x3d8150(StateBlock *self,bool param_1)

{
  lift_icall((void *)&PTR_setCullFace_00bbf938, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d8150(0x2d8150UL, (void *)static_cast<void (*)(StateBlock *, bool)>(&thunk_0x3d8150));
