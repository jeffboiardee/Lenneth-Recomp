#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_reciprocal @ 0x3d0860

void png_reciprocal(void)

{
  lift_icall((void *)&PTR_png_reciprocal_00bbbcc0);
  return;
}


static lift_fn_register lift_reg_png_reciprocal(0x2d0860UL, (void *)static_cast<void (*)()>(&png_reciprocal));
