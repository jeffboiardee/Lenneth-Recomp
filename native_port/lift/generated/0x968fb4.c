#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_PLTE @ 0x968fb4

void lift_c_png_handle_PLTE(long param_1,long param_2,uint param_3) LIFT_C_LABEL("png_handle_PLTE");
void lift_c_png_handle_PLTE(long param_1,long param_2,uint param_3)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  undefined1 *puVar5;
  undefined1 local_308;
  undefined1 local_307;
  undefined1 local_306;
  undefined1 local_300 [3];
  undefined1 auStack_2fd [3];
  undefined1 auStack_2fa [762];
  
  uVar3 = *(uint *)(param_1 + 0x164);
  if ((uVar3 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((uVar3 >> 1 & 1) != 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"duplicate");
  }
  if ((uVar3 >> 2 & 1) != 0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    return;
  }
  *(uint *)(param_1 + 0x164) = uVar3 | 2;
  if ((*(byte *)(param_1 + 0x2af) >> 1 & 1) == 0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"ignored in grayscale PNG");
    return;
  }
  if ((0x300 < param_3) || (param_3 != (param_3 / 3) * 3)) {
    png_crc_finish(param_1,param_3);
    pcVar4 = (char *)("invalid");
    if (*(char *)(param_1 + 0x2af) == '\x03') {
                    /* WARNING: Subroutine does not return */
      png_chunk_error(param_1,"invalid");
    }
    goto LAB_009690e8;
  }
  iVar2 = (int)param_3 / 3;
  if (iVar2 != 0) {
    puVar5 = (undefined1 *)(auStack_2fd);
    do {
      puVar1 = (undefined1 *)(puVar5 + 3);
      png_crc_read(param_1,&local_308,3);
      puVar5[-3] = local_308;
      puVar5[-2] = local_307;
      puVar5[-1] = local_306;
      puVar5 = (undefined1 *)(puVar1);
    } while (puVar1 != auStack_2fa + (ulong)(iVar2 - 1) * 3);
  }
  png_crc_finish(param_1,0);
  png_set_PLTE(param_1,param_2,local_300,iVar2);
  if (*(short *)(param_1 + 0x2a8) == 0) {
    if (param_2 == 0) {
      return;
    }
    uVar3 = *(uint *)(param_2 + 8);
    if ((uVar3 >> 4 & 1) != 0) {
      *(undefined2 *)(param_1 + 0x2a8) = 0;
      goto LAB_009690bc;
    }
  }
  else {
    *(undefined2 *)(param_1 + 0x2a8) = 0;
    if (param_2 == 0) {
      png_chunk_benign_error(param_1,"tRNS must be after");
      return;
    }
LAB_009690bc:
    *(undefined2 *)(param_2 + 0x22) = 0;
    png_chunk_benign_error(param_1,"tRNS must be after");
    uVar3 = *(uint *)(param_2 + 8);
  }
  if ((uVar3 >> 6 & 1) != 0) {
    png_chunk_benign_error(param_1,"hIST must be after");
    uVar3 = *(uint *)(param_2 + 8);
  }
  if ((uVar3 >> 5 & 1) == 0) {
    return;
  }
  pcVar4 = (char *)("bKGD must be after");
LAB_009690e8:
  png_chunk_benign_error(param_1,pcVar4);
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_PLTE_868fb4(0x868fb4UL, (void *)static_cast<void (*)(long, long, uint)>(&lift_c_png_handle_PLTE));
