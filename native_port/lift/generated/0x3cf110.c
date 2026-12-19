#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// waitForQuit @ 0x3cf110

void __thiscall thunk_0x3cf110(TextureCache *self)

{
  lift_icall((void *)&PTR_waitForQuit_00bbb118, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cf110(0x2cf110UL, (void *)static_cast<void (*)(TextureCache *)>(&thunk_0x3cf110));
