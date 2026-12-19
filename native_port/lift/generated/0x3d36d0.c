#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// apply @ 0x3d36d0

void __thiscall thunk_0x3d36d0(GLProgramState *self,Mat4 *param_1)

{
  lift_icall((void *)&PTR_apply_00bbd3f8, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d36d0(0x2d36d0UL, (void *)static_cast<void (*)(GLProgramState *, Mat4 *)>(&thunk_0x3d36d0));
