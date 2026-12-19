#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_benign_error @ 0x9588c4

void lift_c_png_benign_error(long param_1,undefined8 param_2) LIFT_C_LABEL("png_benign_error");
void lift_c_png_benign_error(long param_1,undefined8 param_2)

{
  if ((*(uint *)(param_1 + 0x168) >> 0x14 & 1) == 0) {
    if (((*(uint *)(param_1 + 0x164) >> 0xf & 1) == 0) || (*(int *)(param_1 + 0x250) == 0)) {
                    /* WARNING: Subroutine does not return */
      png_error(param_1,param_2);
    }
                    /* WARNING: Subroutine does not return */
    png_chunk_error();
  }
  if (((*(uint *)(param_1 + 0x164) >> 0xf & 1) == 0) || (*(int *)(param_1 + 0x250) == 0)) {
    png_warning(param_1,param_2);
    return;
  }
  png_chunk_warning();
  return;
}

static lift_fn_register lift_reg_lift_c_png_benign_error_8588c4(0x8588c4UL, (void *)static_cast<void (*)(long, undefined8)>(&lift_c_png_benign_error));
