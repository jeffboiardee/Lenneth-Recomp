#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_create_read_struct @ 0x95cf8c

void lift_c_png_create_read_struct(void) LIFT_C_LABEL("png_create_read_struct");
void lift_c_png_create_read_struct(void)

{
  png_create_read_struct_2();
  return;
}

static lift_fn_register lift_reg_lift_c_png_create_read_struct_85cf8c(0x85cf8cUL, (void *)static_cast<void (*)()>(&lift_c_png_create_read_struct));
