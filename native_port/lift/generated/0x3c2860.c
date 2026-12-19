#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_sBIT @ 0x3c2860

void thunk_0x3c2860__0x3c2860(void);
void thunk_0x3c2860__0x3c2860(void)

{
  lift_icall((void *)&PTR_png_set_sBIT_00bb4cc0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2860(0x2c2860UL, (void *)static_cast<void (*)()>(&thunk_0x3c2860__0x3c2860));
