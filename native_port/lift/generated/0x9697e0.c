#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_sRGB @ 0x9697e0

void lift_c_png_handle_sRGB(long param_1,undefined8 param_2,int param_3) LIFT_C_LABEL("png_handle_sRGB");
void lift_c_png_handle_sRGB(long param_1,undefined8 param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  undefined1 local_1;
  
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) & 6) != 0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    return;
  }
  if (param_3 == 1) {
    png_crc_read(param_1,&local_1);
    iVar2 = png_crc_finish(param_1,0);
    if ((iVar2 == 0) && (uVar1 = *(ushort *)(param_1 + 0x55a), -1 < (short)uVar1)) {
      if ((uVar1 >> 2 & 1) == 0) {
        png_colorspace_set_sRGB(param_1,param_1 + 0x510,local_1);
        png_colorspace_sync(param_1,param_2);
      }
      else {
        *(ushort *)(param_1 + 0x55a) = uVar1 | 0x8000;
        png_colorspace_sync(param_1,param_2);
        png_chunk_benign_error(param_1,"too many profiles");
      }
    }
  }
  else {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"invalid");
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_sRGB_8697e0(0x8697e0UL, (void *)static_cast<void (*)(long, undefined8, int)>(&lift_c_png_handle_sRGB));
