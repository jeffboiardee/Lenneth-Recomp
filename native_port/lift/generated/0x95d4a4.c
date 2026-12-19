#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_update_info @ 0x95d4a4

void lift_c_png_read_update_info(long param_1,undefined8 param_2) LIFT_C_LABEL("png_read_update_info");
void lift_c_png_read_update_info(long param_1,undefined8 param_2)

{
  if (param_1 == 0) {
    return;
  }
  if ((*(uint *)(param_1 + 0x168) >> 6 & 1) == 0) {
    png_read_start_row();
    png_read_transform_info(param_1,param_2);
    return;
  }
  png_app_error(param_1,"png_read_update_info/png_start_read_image: duplicate call");
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_update_info_85d4a4(0x85d4a4UL, (void *)static_cast<void (*)(long, undefined8)>(&lift_c_png_read_update_info));
