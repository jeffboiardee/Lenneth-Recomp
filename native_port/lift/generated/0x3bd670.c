#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_init_filter_functions_neon @ 0x3bd670

void png_init_filter_functions_neon(void)

{
  lift_icall((void *)&PTR_png_init_filter_functions_neon_00bb23c8);
  return;
}


static lift_fn_register lift_reg_png_init_filter_functions_neon(0x2bd670UL, (void *)static_cast<void (*)()>(&png_init_filter_functions_neon));
