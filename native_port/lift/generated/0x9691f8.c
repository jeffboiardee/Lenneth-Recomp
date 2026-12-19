#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_IEND @ 0x9691f8

void lift_c_png_handle_IEND(long param_1,undefined8 param_2,int param_3) LIFT_C_LABEL("png_handle_IEND");
void lift_c_png_handle_IEND(long param_1,undefined8 param_2,int param_3)

{
  if ((*(uint *)(param_1 + 0x164) & 5) != 5) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"out of place");
  }
  *(uint *)(param_1 + 0x164) = *(uint *)(param_1 + 0x164) | 0x18;
  png_crc_finish(param_1,param_3);
  if (param_3 == 0) {
    return;
  }
  png_chunk_benign_error(param_1,"invalid");
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_IEND_8691f8(0x8691f8UL, (void *)static_cast<void (*)(long, undefined8, int)>(&lift_c_png_handle_IEND));
