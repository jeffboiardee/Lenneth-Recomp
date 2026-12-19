#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_read_scanlines @ 0x3d37d0

void thunk_0x3d37d0__0x3d37d0(void);
void thunk_0x3d37d0__0x3d37d0(void)

{
  lift_icall((void *)&PTR_jpeg_read_scanlines_00bbd478);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d37d0(0x2d37d0UL, (void *)static_cast<void (*)()>(&thunk_0x3d37d0__0x3d37d0));
