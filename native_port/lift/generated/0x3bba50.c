#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_IHDR @ 0x3bba50

void thunk_0x3bba50__0x3bba50(void);
void thunk_0x3bba50__0x3bba50(void)

{
  lift_icall((void *)&PTR_png_set_IHDR_00bb15b8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bba50(0x2bba50UL, (void *)static_cast<void (*)()>(&thunk_0x3bba50__0x3bba50));
