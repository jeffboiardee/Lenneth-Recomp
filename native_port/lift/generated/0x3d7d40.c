#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPVRImagesHavePremultipliedAlpha @ 0x3d7d40

void thunk_0x3d7d40(bool param_1)

{
  lift_icall((void *)&PTR_setPVRImagesHavePremultipliedAlpha_00bbf730, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7d40(0x2d7d40UL, (void *)static_cast<void (*)(bool)>(&thunk_0x3d7d40));
