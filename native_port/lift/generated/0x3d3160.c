#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_sync @ 0x3d3160

void thunk_0x3d3160__0x3d3160(void);
void thunk_0x3d3160__0x3d3160(void)

{
  lift_icall((void *)&PTR_png_colorspace_sync_00bbd140);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3160(0x2d3160UL, (void *)static_cast<void (*)()>(&thunk_0x3d3160__0x3d3160));
