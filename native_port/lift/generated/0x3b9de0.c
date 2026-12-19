#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_gamma_significant @ 0x3b9de0

void thunk_0x3b9de0__0x3b9de0(void);
void thunk_0x3b9de0__0x3b9de0(void)

{
  lift_icall((void *)&PTR_png_gamma_significant_00bb0780);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9de0(0x2b9de0UL, (void *)static_cast<void (*)()>(&thunk_0x3b9de0__0x3b9de0));
