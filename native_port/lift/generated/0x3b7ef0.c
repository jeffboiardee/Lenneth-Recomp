#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_check_fp_string @ 0x3b7ef0

void thunk_0x3b7ef0__0x3b7ef0(void);
void thunk_0x3b7ef0__0x3b7ef0(void)

{
  lift_icall((void *)&PTR_png_check_fp_string_00baf808);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7ef0(0x2b7ef0UL, (void *)static_cast<void (*)()>(&thunk_0x3b7ef0__0x3b7ef0));
