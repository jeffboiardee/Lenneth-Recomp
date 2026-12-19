#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_crc_error @ 0x3bb810

void thunk_0x3bb810__0x3bb810(void);
void thunk_0x3bb810__0x3bb810(void)

{
  lift_icall((void *)&PTR_png_crc_error_00bb1498);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb810(0x2bb810UL, (void *)static_cast<void (*)()>(&thunk_0x3bb810__0x3bb810));
