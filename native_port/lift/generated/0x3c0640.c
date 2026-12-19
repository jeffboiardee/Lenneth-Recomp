#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGLProgramState @ 0x3c0640

void __thiscall thunk_0x3c0640(Pass *self)

{
  lift_icall((void *)&PTR_getGLProgramState_00bb3bb0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0640(0x2c0640UL, (void *)static_cast<void (*)(Pass *)>(&thunk_0x3c0640));
