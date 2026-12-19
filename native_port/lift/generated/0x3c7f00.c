#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reset @ 0x3c7f00

void __thiscall thunk_0x3c7f00(FontAtlas *self)

{
  lift_icall((void *)&PTR_reset_00bb7810, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7f00(0x2c7f00UL, (void *)static_cast<void (*)(FontAtlas *)>(&thunk_0x3c7f00));
