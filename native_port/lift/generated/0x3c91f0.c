#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_bKGD @ 0x3c91f0

void thunk_0x3c91f0__0x3c91f0(void);
void thunk_0x3c91f0__0x3c91f0(void)

{
  lift_icall((void *)&PTR_png_handle_bKGD_00bb8188);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c91f0(0x2c91f0UL, (void *)static_cast<void (*)()>(&thunk_0x3c91f0__0x3c91f0));
