#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d86d0 @ 0x3d86d0

void thunk_0x3d86d0(void)

{
  lift_icall((void *)&PTR_FT_Remove_Module_00bbfbf8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d86d0(0x2d86d0UL, (void *)static_cast<void (*)()>(&thunk_0x3d86d0));
