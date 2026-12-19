#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_cHRM @ 0x3c77d0

void thunk_0x3c77d0__0x3c77d0(void);
void thunk_0x3c77d0__0x3c77d0(void)

{
  lift_icall((void *)&PTR_png_handle_cHRM_00bb7478);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c77d0(0x2c77d0UL, (void *)static_cast<void (*)()>(&thunk_0x3c77d0__0x3c77d0));
