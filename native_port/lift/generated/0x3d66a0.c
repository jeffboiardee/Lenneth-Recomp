#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_zstream_error @ 0x3d66a0

void thunk_0x3d66a0__0x3d66a0(void);
void thunk_0x3d66a0__0x3d66a0(void)

{
  lift_icall((void *)&PTR_png_zstream_error_00bbebe0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d66a0(0x2d66a0UL, (void *)static_cast<void (*)()>(&thunk_0x3d66a0__0x3d66a0));
