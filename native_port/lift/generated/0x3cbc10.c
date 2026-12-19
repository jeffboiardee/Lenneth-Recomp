#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_create_png_struct @ 0x3cbc10

void png_create_png_struct(void)

{
  lift_icall((void *)&PTR_png_create_png_struct_00bb9698);
  return;
}


static lift_fn_register lift_reg_png_create_png_struct(0x2cbc10UL, (void *)static_cast<void (*)()>(&png_create_png_struct));
