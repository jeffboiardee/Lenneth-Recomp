#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3ce690

void __thiscall thunk_0x3ce690(GLProgramState *self,GLProgram *param_1)

{
  lift_icall((void *)&PTR_init_00bbabd8, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce690(0x2ce690UL, (void *)static_cast<void (*)(GLProgramState *, GLProgram *)>(&thunk_0x3ce690));
