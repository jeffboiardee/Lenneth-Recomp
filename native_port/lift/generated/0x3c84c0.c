#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bind @ 0x3c84c0

void __thiscall thunk_0x3c84c0(RenderState *self,Pass *param_1)

{
  lift_icall((void *)&PTR_bind_00bb7af0, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c84c0(0x2c84c0UL, (void *)static_cast<void (*)(RenderState *, Pass *)>(&thunk_0x3c84c0));
