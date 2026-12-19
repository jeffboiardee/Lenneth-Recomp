#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x3d2ab0

void thunk_0x3d2ab0(void)

{
  lift_icall((void *)&PTR_getInstance_00bbcde8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d2ab0(0x2d2ab0UL, (void *)static_cast<void (*)()>(&thunk_0x3d2ab0));
