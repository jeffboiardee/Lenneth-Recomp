#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_hIST @ 0x96a57c

void lift_c_png_handle_hIST(long param_1,long param_2,ulong param_3) LIFT_C_LABEL("png_handle_hIST");
void lift_c_png_handle_hIST(long param_1,long param_2,ulong param_3)

{
  uint uVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  undefined1 local_208;
  undefined1 local_207;
  undefined2 auStack_200 [256];
  
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) & 6) == 2) {
    if ((param_2 != 0) && ((*(uint *)(param_2 + 8) >> 6 & 1) != 0)) {
      png_crc_finish(param_1,param_3 & 0xffffffff);
      png_chunk_benign_error(param_1,"duplicate");
      return;
    }
    uVar1 = (uint)(param_3 >> 1) & 0x7fffffff;
    if ((uVar1 != *(ushort *)(param_1 + 0x2a0)) || (0x100 < uVar1)) {
      png_crc_finish(param_1,param_3 & 0xffffffff);
      png_chunk_benign_error(param_1,"invalid");
      return;
    }
    if ((param_3 >> 1 & 0x7fffffff) != 0) {
      puVar3 = (undefined2 *)(auStack_200);
      do {
        png_crc_read(param_1,&local_208,2);
        puVar4 = (undefined2 *)(puVar3 + 1);
        *puVar3 = CONCAT11(local_208,local_207);
        puVar3 = (undefined2 *)(puVar4);
      } while (puVar4 != auStack_200 + (ulong)(uVar1 - 1) + 1);
    }
    iVar2 = png_crc_finish(param_1,0);
    if (iVar2 == 0) {
      png_set_hIST(param_1,param_2,auStack_200);
    }
  }
  else {
    png_crc_finish(param_1,param_3 & 0xffffffff);
    png_chunk_benign_error(param_1,"out of place");
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_hIST_86a57c(0x86a57cUL, (void *)static_cast<void (*)(long, long, ulong)>(&lift_c_png_handle_hIST));
