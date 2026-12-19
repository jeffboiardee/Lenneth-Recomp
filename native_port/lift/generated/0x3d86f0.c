#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertDataToFormat @ 0x3d86f0

void thunk_0x3d86f0(void)

{
  lift_icall((void *)&PTR_convertDataToFormat_00bbfc08);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d86f0(0x2d86f0UL, (void *)static_cast<void (*)()>(&thunk_0x3d86f0));
