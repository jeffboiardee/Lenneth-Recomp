#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// applyGLProgram @ 0x3c6840

void __thiscall thunk_0x3c6840(GLProgramState *self,Mat4 *param_1)

{
  lift_icall((void *)&PTR_applyGLProgram_00bb6cb0, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6840(0x2c6840UL, (void *)static_cast<void (*)(GLProgramState *, Mat4 *)>(&thunk_0x3c6840));
