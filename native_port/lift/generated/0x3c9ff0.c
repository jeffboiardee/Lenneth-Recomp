#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_app_error @ 0x3c9ff0

void thunk_0x3c9ff0__0x3c9ff0(void);
void thunk_0x3c9ff0__0x3c9ff0(void)

{
  lift_icall((void *)&PTR_png_app_error_00bb8888);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c9ff0(0x2c9ff0UL, (void *)static_cast<void (*)()>(&thunk_0x3c9ff0__0x3c9ff0));
