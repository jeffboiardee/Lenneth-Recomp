#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x3d3660

void thunk_0x3d3660(void)

{
  lift_icall((void *)&PTR_create_00bbd3c0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3660(0x2d3660UL, (void *)static_cast<void (*)()>(&thunk_0x3d3660));
