#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_format_number @ 0x3cdc20

void thunk_0x3cdc20__0x3cdc20(void);
void thunk_0x3cdc20__0x3cdc20(void)

{
  lift_icall((void *)&PTR_png_format_number_00bba6a0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cdc20(0x2cdc20UL, (void *)static_cast<void (*)()>(&thunk_0x3cdc20__0x3cdc20));
