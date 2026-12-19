#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsShareableVAO @ 0x3d3f40

void thunk_0x3d3f40(void)

{
  lift_icall((void *)&PTR_supportsShareableVAO_00bbd830);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3f40(0x2d3f40UL, (void *)static_cast<void (*)()>(&thunk_0x3d3f40));
