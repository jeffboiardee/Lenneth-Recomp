#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_icc_set_sRGB @ 0x3ccbd0

void png_icc_set_sRGB(void)

{
  lift_icall((void *)&PTR_png_icc_set_sRGB_00bb9e78);
  return;
}


static lift_fn_register lift_reg_png_icc_set_sRGB(0x2ccbd0UL, (void *)static_cast<void (*)()>(&png_icc_set_sRGB));
