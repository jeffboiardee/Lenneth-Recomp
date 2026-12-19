#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsBGRA8888 @ 0x3d3c10

void __thiscall thunk_0x3d3c10(Configuration *self)

{
  lift_icall((void *)&PTR_supportsBGRA8888_00bbd698, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3c10(0x2d3c10UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3d3c10));
