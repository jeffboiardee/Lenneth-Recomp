#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_reciprocal2 @ 0x3ba0d0

void png_reciprocal2(void)

{
  lift_icall((void *)&PTR_png_reciprocal2_00bb08f8);
  return;
}


static lift_fn_register lift_reg_png_reciprocal2(0x2ba0d0UL, (void *)static_cast<void (*)()>(&png_reciprocal2));
