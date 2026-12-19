#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bind @ 0x3ccc30

void __thiscall thunk_0x3ccc30(Pass *self,Mat4 *param_1)

{
  lift_icall((void *)&PTR_bind_00bb9ea8, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ccc30(0x2ccc30UL, (void *)static_cast<void (*)(Pass *, Mat4 *)>(&thunk_0x3ccc30));
