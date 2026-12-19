#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// applyUniforms @ 0x3ca6f0

void __thiscall thunk_0x3ca6f0(GLProgramState *self)

{
  lift_icall((void *)&PTR_applyUniforms_00bb8c08, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca6f0(0x2ca6f0UL, (void *)static_cast<void (*)(GLProgramState *)>(&thunk_0x3ca6f0));
