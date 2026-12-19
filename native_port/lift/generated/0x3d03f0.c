#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateUniformsAndAttributes @ 0x3d03f0

void __thiscall thunk_0x3d03f0(GLProgramState *self)

{
  lift_icall((void *)&PTR_updateUniformsAndAttributes_00bbba88, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d03f0(0x2d03f0UL, (void *)static_cast<void (*)(GLProgramState *)>(&thunk_0x3d03f0));
