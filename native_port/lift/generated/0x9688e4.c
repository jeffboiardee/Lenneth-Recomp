#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_uint_31 @ 0x9688e4

int lift_c_png_get_uint_31(undefined8 param_1,byte *param_2) LIFT_C_LABEL("png_get_uint_31");
int lift_c_png_get_uint_31(undefined8 param_1,byte *param_2)

{
  int iVar1;
  
  iVar1 = (uint)param_2[1] * 0x10000 + (uint)*param_2 * 0x1000000 + (uint)param_2[3] +
          (uint)param_2[2] * 0x100;
  if (iVar1 < 0) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"PNG unsigned integer out of range");
  }
  return iVar1;
}

static lift_fn_register lift_reg_lift_c_png_get_uint_31_8688e4(0x8688e4UL, (void *)static_cast<int (*)(undefined8, byte *)>(&lift_c_png_get_uint_31));
