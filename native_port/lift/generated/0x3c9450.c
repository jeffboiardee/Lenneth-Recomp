#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_finish_row @ 0x3c9450

void png_read_finish_row(void)

{
  lift_icall((void *)&PTR_png_read_finish_row_00bb82b8);
  return;
}


static lift_fn_register lift_reg_png_read_finish_row(0x2c9450UL, (void *)static_cast<void (*)()>(&png_read_finish_row));
