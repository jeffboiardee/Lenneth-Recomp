#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_start_read_image @ 0x95d4fc

void lift_c_png_start_read_image(long param_1) LIFT_C_LABEL("png_start_read_image");
void lift_c_png_start_read_image(long param_1)

{
  if (param_1 == 0) {
    return;
  }
  if ((*(uint *)(param_1 + 0x168) >> 6 & 1) == 0) {
    png_read_start_row();
    return;
  }
  png_app_error(param_1,"png_start_read_image/png_read_update_info: duplicate call");
  return;
}

static lift_fn_register lift_reg_lift_c_png_start_read_image_85d4fc(0x85d4fcUL, (void *)static_cast<void (*)(long)>(&lift_c_png_start_read_image));
