#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_core_output_dimensions @ 0x3d35b0

void thunk_0x3d35b0__0x3d35b0(void);
void thunk_0x3d35b0__0x3d35b0(void)

{
  lift_icall((void *)&PTR_jpeg_core_output_dimensions_00bbd368);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d35b0(0x2d35b0UL, (void *)static_cast<void (*)()>(&thunk_0x3d35b0__0x3d35b0));
