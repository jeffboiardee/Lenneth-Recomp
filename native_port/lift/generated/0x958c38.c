#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_image_width @ 0x958c38

undefined4 lift_c_png_get_image_width(long param_1,undefined4 *param_2) LIFT_C_LABEL("png_get_image_width");
undefined4 lift_c_png_get_image_width(long param_1,undefined4 *param_2)

{
  if ((param_1 == 0) || (param_2 == (undefined4 *)0x0)) {
    return 0;
  }
  return *param_2;
}

static lift_fn_register lift_reg_lift_c_png_get_image_width_858c38(0x858c38UL, (void *)static_cast<undefined4 (*)(long, undefined4 *)>(&lift_c_png_get_image_width));
