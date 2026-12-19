#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x3d4d30

void thunk_0x3d4d30(void)

{
  lift_icall((void *)&PTR_destroyInstance_00bbdf28);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d4d30(0x2d4d30UL, (void *)static_cast<void (*)()>(&thunk_0x3d4d30));
