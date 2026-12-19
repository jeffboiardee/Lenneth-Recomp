#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_pHYs @ 0x96a6dc

void lift_c_png_handle_pHYs(long param_1,long param_2,int param_3) LIFT_C_LABEL("png_handle_pHYs");
void lift_c_png_handle_pHYs(long param_1,long param_2,int param_3)

{
  int iVar1;
  byte local_18;
  byte local_17;
  byte local_16;
  byte local_15;
  byte local_14;
  byte local_13;
  byte local_12;
  byte local_11;
  undefined1 local_10;
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) >> 2 & 1) == 0) {
    if ((param_2 == 0) || ((*(uint *)(param_2 + 8) >> 7 & 1) == 0)) {
      if (param_3 == 9) {
        png_crc_read(param_1,&local_18);
        iVar1 = png_crc_finish(param_1,0);
        if (iVar1 == 0) {
          png_set_pHYs(param_1,param_2,
                       (uint)local_17 * 0x10000 + (uint)local_18 * 0x1000000 + (uint)local_15 +
                       (uint)local_16 * 0x100,
                       (uint)local_13 * 0x10000 + (uint)local_14 * 0x1000000 + (uint)local_11 +
                       (uint)local_12 * 0x100,local_10);
        }
      }
      else {
        png_crc_finish(param_1,param_3);
        png_chunk_benign_error(param_1,"invalid");
      }
    }
    else {
      png_crc_finish(param_1,param_3);
      png_chunk_benign_error(param_1,"duplicate");
    }
  }
  else {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
  }
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_pHYs_86a6dc(0x86a6dcUL, (void *)static_cast<void (*)(long, long, int)>(&lift_c_png_handle_pHYs));
