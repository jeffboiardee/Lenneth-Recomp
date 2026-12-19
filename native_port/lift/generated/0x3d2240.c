#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_muldiv @ 0x3d2240

void png_muldiv(void)

{
  lift_icall((void *)&PTR_png_muldiv_00bbc9b0);
  return;
}


static lift_fn_register lift_reg_png_muldiv(0x2d2240UL, (void *)static_cast<void (*)()>(&png_muldiv));
