#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_crc_finish @ 0x3b7970

void thunk_0x3b7970__0x3b7970(void);
void thunk_0x3b7970__0x3b7970(void)

{
  lift_icall((void *)&PTR_png_crc_finish_00baf548);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7970(0x2b7970UL, (void *)static_cast<void (*)()>(&thunk_0x3b7970__0x3b7970));
