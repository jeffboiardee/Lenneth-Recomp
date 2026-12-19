#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaxTextureSize @ 0x3d72b0

void __thiscall thunk_0x3d72b0(Configuration *self)

{
  lift_icall((void *)&PTR_getMaxTextureSize_00bbf1e8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d72b0(0x2d72b0UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3d72b0));
