#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_reset_crc @ 0x3ceb20

void thunk_0x3ceb20__0x3ceb20(void);
void thunk_0x3ceb20__0x3ceb20(void)

{
  lift_icall((void *)&PTR_png_reset_crc_00bbae20);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ceb20(0x2ceb20UL, (void *)static_cast<void (*)()>(&thunk_0x3ceb20__0x3ceb20));
