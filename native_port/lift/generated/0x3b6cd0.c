#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_check_fp_number @ 0x3b6cd0

void thunk_0x3b6cd0__0x3b6cd0(void);
void thunk_0x3b6cd0__0x3b6cd0(void)

{
  lift_icall((void *)&PTR_png_check_fp_number_00baeef8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6cd0(0x2b6cd0UL, (void *)static_cast<void (*)()>(&thunk_0x3b6cd0__0x3b6cd0));
