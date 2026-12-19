#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_valid @ 0x958bec

uint lift_c_png_get_valid(long param_1,long param_2,uint param_3) LIFT_C_LABEL("png_get_valid");
uint lift_c_png_get_valid(long param_1,long param_2,uint param_3)

{
  if ((param_1 == 0) || (param_2 == 0)) {
    return 0;
  }
  return param_3 & *(uint *)(param_2 + 8);
}

static lift_fn_register lift_reg_lift_c_png_get_valid_858bec(0x858becUL, (void *)static_cast<uint (*)(long, long, uint)>(&lift_c_png_get_valid));
