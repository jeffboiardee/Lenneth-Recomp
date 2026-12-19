#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_strip_16 @ 0x9615c4

void lift_c_png_set_strip_16(long param_1) LIFT_C_LABEL("png_set_strip_16");
void lift_c_png_set_strip_16(long param_1)

{
  if (param_1 != 0) {
    if ((*(uint *)(param_1 + 0x168) >> 6 & 1) != 0) {
      png_app_error(param_1,"invalid after png_start_read_image or png_read_update_info");
      return;
    }
    *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) | 0x4000;
    *(uint *)(param_1 + 0x16c) = *(uint *)(param_1 + 0x16c) | 0x400;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_strip_16_8615c4(0x8615c4UL, (void *)static_cast<void (*)(long)>(&lift_c_png_set_strip_16));
