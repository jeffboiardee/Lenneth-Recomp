#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initGLView @ 0x3bee50

void __thiscall thunk_0x3bee50(Renderer *self)

{
  lift_icall((void *)&PTR_initGLView_00bb2fb8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bee50(0x2bee50UL, (void *)static_cast<void (*)(Renderer *)>(&thunk_0x3bee50));
