#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x3d2910

void thunk_0x3d2910(void)

{
  lift_icall((void *)&PTR_destroyInstance_00bbcd18);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d2910(0x2d2910UL, (void *)static_cast<void (*)()>(&thunk_0x3d2910));
