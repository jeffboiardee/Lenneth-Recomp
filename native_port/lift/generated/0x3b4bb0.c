#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_gAMA @ 0x3b4bb0

void thunk_0x3b4bb0__0x3b4bb0(void);
void thunk_0x3b4bb0__0x3b4bb0(void)

{
  lift_icall((void *)&PTR_png_handle_gAMA_00bade68);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b4bb0(0x2b4bb0UL, (void *)static_cast<void (*)()>(&thunk_0x3b4bb0__0x3b4bb0));
