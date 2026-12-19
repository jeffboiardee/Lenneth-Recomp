#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_palette_to_rgb @ 0x96230c

void lift_c_png_set_palette_to_rgb(long param_1) LIFT_C_LABEL("png_set_palette_to_rgb");
void lift_c_png_set_palette_to_rgb(long param_1)

{
  if (param_1 != 0) {
    if ((*(uint *)(param_1 + 0x168) >> 6 & 1) != 0) {
      png_app_error(param_1,"invalid after png_start_read_image or png_read_update_info");
      return;
    }
    *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) | 0x4000;
    *(uint *)(param_1 + 0x16c) = *(uint *)(param_1 + 0x16c) | 0x2001000;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_palette_to_rgb_86230c(0x86230cUL, (void *)static_cast<void (*)(long)>(&lift_c_png_set_palette_to_rgb));
