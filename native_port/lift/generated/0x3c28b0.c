#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_oFFs @ 0x3c28b0

void thunk_0x3c28b0__0x3c28b0(void);
void thunk_0x3c28b0__0x3c28b0(void)

{
  lift_icall((void *)&PTR_png_handle_oFFs_00bb4ce8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c28b0(0x2c28b0UL, (void *)static_cast<void (*)()>(&thunk_0x3c28b0__0x3c28b0));
