#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_warning @ 0x3c45d0

void thunk_0x3c45d0__0x3c45d0(void);
void thunk_0x3c45d0__0x3c45d0(void)

{
  lift_icall((void *)&PTR_png_warning_00bb5b78);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c45d0(0x2c45d0UL, (void *)static_cast<void (*)()>(&thunk_0x3c45d0__0x3c45d0));
