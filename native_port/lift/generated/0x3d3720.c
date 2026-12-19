#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_IHDR @ 0x3d3720

void thunk_0x3d3720__0x3d3720(void);
void thunk_0x3d3720__0x3d3720(void)

{
  lift_icall((void *)&PTR_png_handle_IHDR_00bbd420);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3720(0x2d3720UL, (void *)static_cast<void (*)()>(&thunk_0x3d3720__0x3d3720));
