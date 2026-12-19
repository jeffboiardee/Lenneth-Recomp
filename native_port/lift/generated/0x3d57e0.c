#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_finish_IDAT @ 0x3d57e0

void thunk_0x3d57e0__0x3d57e0(void);
void thunk_0x3d57e0__0x3d57e0(void)

{
  lift_icall((void *)&PTR_png_read_finish_IDAT_00bbe480);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d57e0(0x2d57e0UL, (void *)static_cast<void (*)()>(&thunk_0x3d57e0__0x3d57e0));
