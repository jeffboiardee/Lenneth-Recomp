#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getTextureDataForText @ 0x3d5e80

void __thiscall thunk_0x3d5e80(void)

{
  lift_icall((void *)&PTR_getTextureDataForText_00bbe7d0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5e80(0x2d5e80UL, (void *)static_cast<void (*)()>(&thunk_0x3d5e80));
