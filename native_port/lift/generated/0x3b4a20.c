#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDepthTest @ 0x3b4a20

void __thiscall thunk_0x3b4a20(Renderer *self,bool param_1)

{
  lift_icall((void *)&PTR_setDepthTest_00badda0, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b4a20(0x2b4a20UL, (void *)static_cast<void (*)(Renderer *, bool)>(&thunk_0x3b4a20));
