#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_bit_depth @ 0x958c68

undefined1 lift_c_png_get_bit_depth(long param_1,long param_2) LIFT_C_LABEL("png_get_bit_depth");
undefined1 lift_c_png_get_bit_depth(long param_1,long param_2)

{
  if ((param_1 == 0) || (param_2 == 0)) {
    return 0;
  }
  return *(undefined1 *)(param_2 + 0x24);
}

static lift_fn_register lift_reg_lift_c_png_get_bit_depth_858c68(0x858c68UL, (void *)static_cast<undefined1 (*)(long, long)>(&lift_c_png_get_bit_depth));
