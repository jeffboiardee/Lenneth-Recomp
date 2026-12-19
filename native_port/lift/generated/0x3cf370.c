#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Mat4 @ 0x3cf370

void __thiscall thunk_0x3cf370(Mat4 *self,Mat4 *param_1)

{
  lift_icall((void *)&PTR_Mat4_00bbb248, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cf370(0x2cf370UL, (void *)static_cast<void (*)(Mat4 *, Mat4 *)>(&thunk_0x3cf370));
