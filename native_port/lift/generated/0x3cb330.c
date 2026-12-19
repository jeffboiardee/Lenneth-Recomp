#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4B @ 0x3cb330

void __thiscall thunk_0x3cb330(Color4B *self)

{
  lift_icall((void *)&PTR_Color4B_00bb9228, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb330(0x2cb330UL, (void *)static_cast<void (*)(Color4B *)>(&thunk_0x3cb330));
