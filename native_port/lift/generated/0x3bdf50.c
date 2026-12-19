#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_sPLT @ 0x3bdf50

void thunk_0x3bdf50__0x3bdf50(void);
void thunk_0x3bdf50__0x3bdf50(void)

{
  lift_icall((void *)&PTR_png_handle_sPLT_00bb2838);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bdf50(0x2bdf50UL, (void *)static_cast<void (*)()>(&thunk_0x3bdf50__0x3bdf50));
