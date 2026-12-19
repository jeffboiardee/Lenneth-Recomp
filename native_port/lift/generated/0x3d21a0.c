#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindTexture2D @ 0x3d21a0

void thunk_0x3d21a0(uint param_1)

{
  lift_icall((void *)&PTR_bindTexture2D_00bbc960, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d21a0(0x2d21a0UL, (void *)static_cast<void (*)(uint)>(&thunk_0x3d21a0));
