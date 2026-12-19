#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// render @ 0x3c2f00

void __thiscall thunk_0x3c2f00(Renderer *self)

{
  lift_icall((void *)&PTR_render_00bb5010, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2f00(0x2c2f00UL, (void *)static_cast<void (*)(Renderer *)>(&thunk_0x3c2f00));
