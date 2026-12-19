#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setupVBOAndVAO @ 0x3b57c0

void __thiscall thunk_0x3b57c0(Renderer *self)

{
  lift_icall((void *)&PTR_setupVBOAndVAO_00bae470, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b57c0(0x2b57c0UL, (void *)static_cast<void (*)(Renderer *)>(&thunk_0x3b57c0));
