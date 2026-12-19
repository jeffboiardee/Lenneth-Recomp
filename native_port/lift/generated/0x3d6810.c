#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearAllFBOs @ 0x3d6810

void thunk_0x3d6810(void)

{
  lift_icall((void *)&PTR_clearAllFBOs_00bbec98);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6810(0x2d6810UL, (void *)static_cast<void (*)()>(&thunk_0x3d6810));
