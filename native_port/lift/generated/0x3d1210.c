#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawScene @ 0x3d1210

void __thiscall thunk_0x3d1210(Director *self)

{
  lift_icall((void *)&PTR_drawScene_00bbc198, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1210(0x2d1210UL, (void *)static_cast<void (*)(Director *)>(&thunk_0x3d1210));
