#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x3d5430

void thunk_0x3d5430(void)

{
  lift_icall((void *)&PTR_getInstance_00bbe2a8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5430(0x2d5430UL, (void *)static_cast<void (*)()>(&thunk_0x3d5430));
