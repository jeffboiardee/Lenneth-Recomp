#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_read_fn @ 0x3b9cc0

void png_set_read_fn(void)

{
  lift_icall((void *)&PTR_png_set_read_fn_00bb06f0);
  return;
}


static lift_fn_register lift_reg_png_set_read_fn(0x2b9cc0UL, (void *)static_cast<void (*)()>(&png_set_read_fn));
