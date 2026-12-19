#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getType @ 0x3d1be0

void __thiscall thunk_0x3d1be0(IndexBuffer *self)

{
  lift_icall((void *)&PTR_getType_00bbc680, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1be0(0x2d1be0UL, (void *)static_cast<void (*)(IndexBuffer *)>(&thunk_0x3d1be0));
