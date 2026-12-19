#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_benign_error @ 0x3ca210

void thunk_0x3ca210__0x3ca210(void);
void thunk_0x3ca210__0x3ca210(void)

{
  lift_icall((void *)&PTR_png_benign_error_00bb8998);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca210(0x2ca210UL, (void *)static_cast<void (*)()>(&thunk_0x3ca210__0x3ca210));
