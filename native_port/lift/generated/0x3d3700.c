#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x3d3700

void __thiscall thunk_0x3d3700(EventListenerVector *self)

{
  lift_icall((void *)&PTR_clear_00bbd410, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3700(0x2d3700UL, (void *)static_cast<void (*)(EventListenerVector *)>(&thunk_0x3d3700));
