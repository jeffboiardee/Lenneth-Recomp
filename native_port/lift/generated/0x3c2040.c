#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_packing @ 0x3c2040

void thunk_0x3c2040__0x3c2040(void);
void thunk_0x3c2040__0x3c2040(void)

{
  lift_icall((void *)&PTR_png_set_packing_00bb48b0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2040(0x2c2040UL, (void *)static_cast<void (*)()>(&thunk_0x3c2040__0x3c2040));
