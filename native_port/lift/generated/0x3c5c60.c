#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_hIST @ 0x3c5c60

void thunk_0x3c5c60__0x3c5c60(void);
void thunk_0x3c5c60__0x3c5c60(void)

{
  lift_icall((void *)&PTR_png_handle_hIST_00bb66c0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5c60(0x2c5c60UL, (void *)static_cast<void (*)()>(&thunk_0x3c5c60__0x3c5c60));
