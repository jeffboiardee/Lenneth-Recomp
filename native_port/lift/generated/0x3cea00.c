#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_calculate_crc @ 0x3cea00

void thunk_0x3cea00__0x3cea00(void);
void thunk_0x3cea00__0x3cea00(void)

{
  lift_icall((void *)&PTR_png_calculate_crc_00bbad90);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cea00(0x2cea00UL, (void *)static_cast<void (*)()>(&thunk_0x3cea00__0x3cea00));
