#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GLProgramState @ 0x3d3750

void __thiscall thunk_0x3d3750(GLProgramState *self)

{
  lift_icall((void *)&PTR_GLProgramState_00bbd438, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3750(0x2d3750UL, (void *)static_cast<void (*)(GLProgramState *)>(&thunk_0x3d3750));
