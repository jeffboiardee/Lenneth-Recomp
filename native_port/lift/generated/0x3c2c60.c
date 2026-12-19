#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_tIME @ 0x3c2c60

void thunk_0x3c2c60__0x3c2c60(void);
void thunk_0x3c2c60__0x3c2c60(void)

{
  lift_icall((void *)&PTR_png_handle_tIME_00bb4ec0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2c60(0x2c2c60UL, (void *)static_cast<void (*)()>(&thunk_0x3c2c60__0x3c2c60));
