#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d66f0 @ 0x3d66f0

void thunk_0x3d66f0(void)

{
  lift_icall((void *)&PTR_etc1_pkm_get_width_00bbec08);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d66f0(0x2d66f0UL, (void *)static_cast<void (*)()>(&thunk_0x3d66f0));
