#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setProjectionMatrixDirty @ 0x3d45e0

void thunk_0x3d45e0(void)

{
  lift_icall((void *)&PTR_setProjectionMatrixDirty_00bbdb80);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d45e0(0x2d45e0UL, (void *)static_cast<void (*)()>(&thunk_0x3d45e0));
