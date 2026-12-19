#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_sPLT @ 0x3c30b0

void png_set_sPLT(void)

{
  lift_icall((void *)&PTR_png_set_sPLT_00bb50e8);
  return;
}


static lift_fn_register lift_reg_png_set_sPLT(0x2c30b0UL, (void *)static_cast<void (*)()>(&png_set_sPLT));
