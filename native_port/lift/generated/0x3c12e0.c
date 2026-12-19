#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCameras @ 0x3c12e0

void __thiscall thunk_0x3c12e0(Scene *self)

{
  lift_icall((void *)&PTR_getCameras_00bb4200, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c12e0(0x2c12e0UL, (void *)static_cast<void (*)(Scene *)>(&thunk_0x3c12e0));
