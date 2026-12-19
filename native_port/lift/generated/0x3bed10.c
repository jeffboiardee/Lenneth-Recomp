#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color3B @ 0x3bed10

void __thiscall thunk_0x3bed10(Color3B *self)

{
  lift_icall((void *)&PTR_Color3B_00bb2f18, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bed10(0x2bed10UL, (void *)static_cast<void (*)(Color3B *)>(&thunk_0x3bed10));
