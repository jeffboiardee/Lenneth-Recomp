#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_sync_info @ 0x3c1110

void thunk_0x3c1110__0x3c1110(void);
void thunk_0x3c1110__0x3c1110(void)

{
  lift_icall((void *)&PTR_png_colorspace_sync_info_00bb4118);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1110(0x2c1110UL, (void *)static_cast<void (*)()>(&thunk_0x3c1110__0x3c1110));
