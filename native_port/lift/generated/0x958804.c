#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_app_warning @ 0x958804

void lift_c_png_app_warning(long param_1) LIFT_C_LABEL("png_app_warning");
void lift_c_png_app_warning(long param_1)

{
  if ((*(uint *)(param_1 + 0x168) >> 0x15 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_error();
  }
  png_warning();
  return;
}

static lift_fn_register lift_reg_lift_c_png_app_warning_858804(0x858804UL, (void *)static_cast<void (*)(long)>(&lift_c_png_app_warning));
