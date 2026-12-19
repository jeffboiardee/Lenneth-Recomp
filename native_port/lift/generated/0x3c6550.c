#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGLProgramState @ 0x3c6550

void __thiscall
thunk_0x3c6550(GLProgramStateCache *self,GLProgram *param_1)

{
  lift_icall((void *)&PTR_getGLProgramState_00bb6b38, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6550(0x2c6550UL, (void *)static_cast<void (*)(GLProgramStateCache *, GLProgram *)>(&thunk_0x3c6550));
