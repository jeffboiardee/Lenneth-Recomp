#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reset @ 0x3d2530

void __thiscall thunk_0x3d2530(Director *self)

{
  lift_icall((void *)&PTR_reset_00bbcb28, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d2530(0x2d2530UL, (void *)static_cast<void (*)(Director *)>(&thunk_0x3d2530));
