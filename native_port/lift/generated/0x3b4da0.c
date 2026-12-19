#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_valid @ 0x3b4da0

void thunk_0x3b4da0__0x3b4da0(void);
void thunk_0x3b4da0__0x3b4da0(void)

{
  lift_icall((void *)&PTR_png_get_valid_00badf60);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b4da0(0x2b4da0UL, (void *)static_cast<void (*)()>(&thunk_0x3b4da0__0x3b4da0));
