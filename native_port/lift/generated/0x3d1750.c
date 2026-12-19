#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsS3TC @ 0x3d1750

void __thiscall thunk_0x3d1750(Configuration *self)

{
  lift_icall((void *)&PTR_supportsS3TC_00bbc438, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1750(0x2d1750UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3d1750));
