#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_build_gamma_table @ 0x3c8ef0

void png_build_gamma_table(void)

{
  lift_icall((void *)&PTR_png_build_gamma_table_00bb8008);
  return;
}


static lift_fn_register lift_reg_png_build_gamma_table(0x2c8ef0UL, (void *)static_cast<void (*)()>(&png_build_gamma_table));
