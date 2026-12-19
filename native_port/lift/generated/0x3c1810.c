#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_bKGD @ 0x3c1810

void thunk_0x3c1810__0x3c1810(void);
void thunk_0x3c1810__0x3c1810(void)

{
  lift_icall((void *)&PTR_png_set_bKGD_00bb4498);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1810(0x2c1810UL, (void *)static_cast<void (*)()>(&thunk_0x3c1810__0x3c1810));
