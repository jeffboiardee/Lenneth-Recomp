#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// use @ 0x3c5e00

void __thiscall thunk_0x3c5e00(VertexData *self)

{
  lift_icall((void *)&PTR_use_00bb6790, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5e00(0x2c5e00UL, (void *)static_cast<void (*)(VertexData *)>(&thunk_0x3c5e00));
