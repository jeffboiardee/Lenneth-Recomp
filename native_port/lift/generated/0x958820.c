#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_app_error @ 0x958820

void lift_c_png_app_error(long param_1) LIFT_C_LABEL("png_app_error");
void lift_c_png_app_error(long param_1)

{
  if ((*(uint *)(param_1 + 0x168) >> 0x16 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_error();
  }
  png_warning();
  return;
}

static lift_fn_register lift_reg_lift_c_png_app_error_858820(0x858820UL, (void *)static_cast<void (*)(long)>(&lift_c_png_app_error));
