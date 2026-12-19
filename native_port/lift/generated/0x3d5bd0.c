#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_sRGB @ 0x3d5bd0

void thunk_0x3d5bd0__0x3d5bd0(void);
void thunk_0x3d5bd0__0x3d5bd0(void)

{
  lift_icall((void *)&PTR_png_handle_sRGB_00bbe678);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5bd0(0x2d5bd0UL, (void *)static_cast<void (*)()>(&thunk_0x3d5bd0__0x3d5bd0));
