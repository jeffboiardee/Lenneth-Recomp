#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_tIME @ 0x96af58

void lift_c_png_handle_tIME(long param_1,long param_2,int param_3) LIFT_C_LABEL("png_handle_tIME");
void lift_c_png_handle_tIME(long param_1,long param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  undefined1 local_10 [2];
  undefined1 local_e;
  undefined1 local_d;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_6;
  undefined1 local_5;
  undefined1 local_4;
  undefined1 local_3;
  undefined1 local_2;
  
  uVar1 = *(uint *)(param_1 + 0x164);
  if ((uVar1 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((param_2 != 0) && ((*(uint *)(param_2 + 8) >> 9 & 1) != 0)) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"duplicate");
    return;
  }
  if ((uVar1 >> 2 & 1) != 0) {
    *(uint *)(param_1 + 0x164) = uVar1 | 8;
  }
  if (param_3 == 7) {
    png_crc_read(param_1,local_10);
    iVar2 = png_crc_finish(param_1,0);
    if (iVar2 == 0) {
      local_2 = local_a;
      local_3 = local_b;
      local_4 = local_c;
      local_5 = local_d;
      local_6 = local_e;
      png_set_tIME(param_1,param_2);
    }
  }
  else {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"invalid");
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_tIME_86af58(0x86af58UL, (void *)static_cast<void (*)(long, long, int)>(&lift_c_png_handle_tIME));
