#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// multiply @ 0x3bb5b0

void __thiscall thunk_0x3bb5b0(Mat4 *self,Mat4 *param_1)

{
  lift_icall((void *)&PTR_multiply_00bb1368, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb5b0(0x2bb5b0UL, (void *)static_cast<void (*)(Mat4 *, Mat4 *)>(&thunk_0x3bb5b0));
