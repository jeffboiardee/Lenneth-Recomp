#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// findVolotileTexture @ 0x3d1c10

void thunk_0x3d1c10(Texture2D *param_1)

{
  lift_icall((void *)&PTR_findVolotileTexture_00bbc698, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1c10(0x2d1c10UL, (void *)static_cast<void (*)(Texture2D *)>(&thunk_0x3d1c10));
