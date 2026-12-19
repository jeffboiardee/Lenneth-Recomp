#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~RenderCommand @ 0x87aef8

/* thunk_0x87aef8() */

void __thiscall thunk_0x87aef8(RenderCommand *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x87aef8(0x77aef8UL, (void *)static_cast<void (*)(RenderCommand *)>(&thunk_0x87aef8));
