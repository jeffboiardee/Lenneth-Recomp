#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// execute @ 0x3d3690

void __thiscall thunk_0x3d3690(CustomCommand *self)

{
  lift_icall((void *)&PTR_execute_00bbd3d8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3690(0x2d3690UL, (void *)static_cast<void (*)(CustomCommand *)>(&thunk_0x3d3690));
