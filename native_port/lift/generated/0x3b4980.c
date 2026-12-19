#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_gamma_8bit_correct @ 0x3b4980

void png_gamma_8bit_correct(void)

{
  lift_icall((void *)&PTR_png_gamma_8bit_correct_00badd50);
  return;
}


static lift_fn_register lift_reg_png_gamma_8bit_correct(0x2b4980UL, (void *)static_cast<void (*)()>(&png_gamma_8bit_correct));
