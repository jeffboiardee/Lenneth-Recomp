#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformsForBuiltins @ 0x3b5e50

void __thiscall thunk_0x3b5e50(GLProgram *self,Mat4 *param_1)

{
  lift_icall((void *)&PTR_setUniformsForBuiltins_00bae7b8, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5e50(0x2b5e50UL, (void *)static_cast<void (*)(GLProgram *, Mat4 *)>(&thunk_0x3b5e50));
