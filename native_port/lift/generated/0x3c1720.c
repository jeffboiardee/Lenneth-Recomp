#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_app_warning @ 0x3c1720

void thunk_0x3c1720__0x3c1720(void);
void thunk_0x3c1720__0x3c1720(void)

{
  lift_icall((void *)&PTR_png_app_warning_00bb4420);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1720(0x2c1720UL, (void *)static_cast<void (*)()>(&thunk_0x3c1720__0x3c1720));
