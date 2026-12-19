#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x3b9570

void __thiscall thunk_0x3b9570(Renderer *self)

{
  lift_icall((void *)&PTR_clear_00bb0348, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9570(0x2b9570UL, (void *)static_cast<void (*)(Renderer *)>(&thunk_0x3b9570));
