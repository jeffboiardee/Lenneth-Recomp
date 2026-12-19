#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d55f0 @ 0x3d55f0

void thunk_0x3d55f0(void)

{
  lift_icall((void *)&PTR_FT_Stream_Close_00bbe388);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d55f0(0x2d55f0UL, (void *)static_cast<void (*)()>(&thunk_0x3d55f0));
