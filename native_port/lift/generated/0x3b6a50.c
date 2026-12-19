#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_sig @ 0x3b6a50

void thunk_0x3b6a50__0x3b6a50(void);
void thunk_0x3b6a50__0x3b6a50(void)

{
  lift_icall((void *)&PTR_png_read_sig_00baedb8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6a50(0x2b6a50UL, (void *)static_cast<void (*)()>(&thunk_0x3b6a50__0x3b6a50));
