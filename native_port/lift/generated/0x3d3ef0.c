#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d3ef0 @ 0x3d3ef0

void thunk_0x3d3ef0(void)

{
  lift_icall((void *)&PTR_FT_List_Finalize_00bbd808);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3ef0(0x2d3ef0UL, (void *)static_cast<void (*)()>(&thunk_0x3d3ef0));
