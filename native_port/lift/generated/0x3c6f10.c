#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_unknown @ 0x3c6f10

void thunk_0x3c6f10__0x3c6f10(void);
void thunk_0x3c6f10__0x3c6f10(void)

{
  lift_icall((void *)&PTR_png_handle_unknown_00bb7018);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6f10(0x2c6f10UL, (void *)static_cast<void (*)()>(&thunk_0x3c6f10__0x3c6f10));
