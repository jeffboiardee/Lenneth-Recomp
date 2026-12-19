#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// draw @ 0x3d6800

void __thiscall thunk_0x3d6800(Primitive *self)

{
  lift_icall((void *)&PTR_draw_00bbec90, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6800(0x2d6800UL, (void *)static_cast<void (*)(Primitive *)>(&thunk_0x3d6800));
