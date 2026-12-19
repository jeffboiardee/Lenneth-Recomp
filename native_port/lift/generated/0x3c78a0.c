#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_pHYs @ 0x3c78a0

void thunk_0x3c78a0__0x3c78a0(void);
void thunk_0x3c78a0__0x3c78a0(void)

{
  lift_icall((void *)&PTR_png_handle_pHYs_00bb74e0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c78a0(0x2c78a0UL, (void *)static_cast<void (*)()>(&thunk_0x3c78a0__0x3c78a0));
