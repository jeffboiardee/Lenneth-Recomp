#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_start_read_image @ 0x3c28c0

void thunk_0x3c28c0__0x3c28c0(void);
void thunk_0x3c28c0__0x3c28c0(void)

{
  lift_icall((void *)&PTR_png_start_read_image_00bb4cf0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c28c0(0x2c28c0UL, (void *)static_cast<void (*)()>(&thunk_0x3c28c0__0x3c28c0));
