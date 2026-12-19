#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// applyAttributes @ 0x3baf00

void __thiscall thunk_0x3baf00(GLProgramState *self,bool param_1)

{
  lift_icall((void *)&PTR_applyAttributes_00bb1010, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3baf00(0x2baf00UL, (void *)static_cast<void (*)(GLProgramState *, bool)>(&thunk_0x3baf00));
