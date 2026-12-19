#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_tIME @ 0x3cedd0

void thunk_0x3cedd0__0x3cedd0(void);
void thunk_0x3cedd0__0x3cedd0(void)

{
  lift_icall((void *)&PTR_png_set_tIME_00bbaf78);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cedd0(0x2cedd0UL, (void *)static_cast<void (*)()>(&thunk_0x3cedd0__0x3cedd0));
