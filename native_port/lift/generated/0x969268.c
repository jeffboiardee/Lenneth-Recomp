#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_gAMA @ 0x969268

void lift_c_png_handle_gAMA(long param_1,undefined8 param_2,int param_3) LIFT_C_LABEL("png_handle_gAMA");
void lift_c_png_handle_gAMA(long param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  byte local_8;
  byte local_7;
  byte local_6;
  byte local_5;
  
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) & 6) != 0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    return;
  }
  if (param_3 == 4) {
    png_crc_read(param_1,&local_8);
    iVar1 = png_crc_finish(param_1,0);
    if (iVar1 == 0) {
      iVar1 = (uint)local_7 * 0x10000 + (uint)local_8 * 0x1000000 + (uint)local_5 +
              (uint)local_6 * 0x100;
      if (iVar1 < 0) {
        iVar1 = -1;
      }
      png_colorspace_set_gamma(param_1,param_1 + 0x510,iVar1);
      png_colorspace_sync(param_1,param_2);
    }
  }
  else {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"invalid");
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_gAMA_869268(0x869268UL, (void *)static_cast<void (*)(long, undefined8, int)>(&lift_c_png_handle_gAMA));
