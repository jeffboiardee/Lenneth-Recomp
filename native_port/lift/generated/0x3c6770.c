#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_gamma_16bit_correct @ 0x3c6770

void png_gamma_16bit_correct(void)

{
  lift_icall((void *)&PTR_png_gamma_16bit_correct_00bb6c48);
  return;
}


static lift_fn_register lift_reg_png_gamma_16bit_correct(0x2c6770UL, (void *)static_cast<void (*)()>(&png_gamma_16bit_correct));
