#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// RenderCommand @ 0x3d79b0

void __thiscall thunk_0x3d79b0(RenderCommand *self)

{
  lift_icall((void *)&PTR_RenderCommand_00bbf568, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d79b0(0x2d79b0UL, (void *)static_cast<void (*)(RenderCommand *)>(&thunk_0x3d79b0));
