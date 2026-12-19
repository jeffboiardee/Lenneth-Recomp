#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMatrix @ 0x3d7ec0

void __thiscall thunk_0x3d7ec0(void)

{
  lift_icall((void *)&PTR_getMatrix_00bbf7f0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7ec0(0x2d7ec0UL, (void *)static_cast<void (*)()>(&thunk_0x3d7ec0));
