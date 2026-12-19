#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4F @ 0x3d7b10

void __thiscall thunk_0x3d7b10(Color4F *self)

{
  lift_icall((void *)&PTR_Color4F_00bbf618, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7b10(0x2d7b10UL, (void *)static_cast<void (*)(Color4F *)>(&thunk_0x3d7b10));
