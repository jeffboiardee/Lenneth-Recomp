#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// use @ 0x3d5ae0

void __thiscall thunk_0x3d5ae0(GLProgram *self)

{
  lift_icall((void *)&PTR_use_00bbe600, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5ae0(0x2d5ae0UL, (void *)static_cast<void (*)(GLProgram *)>(&thunk_0x3d5ae0));
