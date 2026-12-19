#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_pHYs @ 0x3cfc90

void thunk_0x3cfc90__0x3cfc90(void);
void thunk_0x3cfc90__0x3cfc90(void)

{
  lift_icall((void *)&PTR_png_set_pHYs_00bbb6d8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cfc90(0x2cfc90UL, (void *)static_cast<void (*)()>(&thunk_0x3cfc90__0x3cfc90));
