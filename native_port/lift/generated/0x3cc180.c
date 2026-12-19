#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getUniform @ 0x3cc180

void __thiscall thunk_0x3cc180(GLProgram *self,void *param_1)

{
  lift_icall((void *)&PTR_getUniform_00bb9950, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cc180(0x2cc180UL, (void *)static_cast<void (*)(GLProgram *, void *)>(&thunk_0x3cc180));
