#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_image_height @ 0x958c50

undefined4 lift_c_png_get_image_height(long param_1,long param_2) LIFT_C_LABEL("png_get_image_height");
undefined4 lift_c_png_get_image_height(long param_1,long param_2)

{
  if ((param_1 == 0) || (param_2 == 0)) {
    return 0;
  }
  return *(undefined4 *)(param_2 + 4);
}

static lift_fn_register lift_reg_lift_c_png_get_image_height_858c50(0x858c50UL, (void *)static_cast<undefined4 (*)(long, long)>(&lift_c_png_get_image_height));
