#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_bKGD @ 0x96a350

void lift_c_png_handle_bKGD(long param_1,long param_2,int param_3) LIFT_C_LABEL("png_handle_bKGD");
void lift_c_png_handle_bKGD(long param_1,long param_2,int param_3)

{
  long lVar1;
  uint uVar2;
  ushort uVar3;
  int iVar4;
  byte local_18;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  undefined1 local_14;
  undefined1 local_13;
  byte local_10 [2];
  ushort local_e;
  ushort local_c;
  ushort local_a;
  ushort local_8;
  
  uVar2 = *(uint *)(param_1 + 0x164);
  if ((uVar2 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((uVar2 >> 2 & 1) != 0) {
LAB_0096a3d4:
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    return;
  }
  if (*(byte *)(param_1 + 0x2af) == 3) {
    if ((uVar2 >> 1 & 1) == 0) goto LAB_0096a3d4;
    if ((param_2 != 0) && ((*(uint *)(param_2 + 8) >> 5 & 1) != 0)) goto LAB_0096a418;
    iVar4 = 1;
  }
  else {
    if ((param_2 != 0) && ((*(uint *)(param_2 + 8) >> 5 & 1) != 0)) {
LAB_0096a418:
      png_crc_finish(param_1,param_3);
      png_chunk_benign_error(param_1,"duplicate");
      return;
    }
    iVar4 = 6;
    if ((*(byte *)(param_1 + 0x2af) & 2) == 0) {
      iVar4 = 2;
    }
  }
  if (param_3 != iVar4) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"invalid");
    return;
  }
  png_crc_read(param_1,&local_18);
  iVar4 = png_crc_finish(param_1,0);
  if (iVar4 != 0) {
    return;
  }
  if (*(byte *)(param_1 + 0x2af) == 3) {
    local_10[0] = local_18;
    if ((param_2 == 0) || (uVar3 = *(ushort *)(param_2 + 0x20), uVar3 == 0)) {
      local_a = 0;
      local_c = 0;
      local_e = 0;
      local_8 = 0;
    }
    else {
      if (uVar3 < local_18 || uVar3 == local_18) {
        png_chunk_benign_error(param_1,"invalid index");
        return;
      }
      lVar1 = *(long *)(param_1 + 0x298) + (ulong)local_18 * 3;
      local_e = (ushort)*(byte *)(*(long *)(param_1 + 0x298) + (ulong)local_18 * 3);
      local_c = (ushort)*(byte *)(lVar1 + 1);
      local_a = (ushort)*(byte *)(lVar1 + 2);
      local_8 = 0;
    }
  }
  else if ((*(byte *)(param_1 + 0x2af) >> 1 & 1) == 0) {
    local_10[0] = 0;
    local_e = CONCAT11(local_18,local_17);
    local_c = local_e;
    local_a = local_e;
    local_8 = local_e;
  }
  else {
    local_e = CONCAT11(local_18,local_17);
    local_c = CONCAT11(local_16,local_15);
    local_10[0] = 0;
    local_a = CONCAT11(local_14,local_13);
    local_8 = 0;
  }
  png_set_bKGD(param_1,param_2,local_10);
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_bKGD_86a350(0x86a350UL, (void *)static_cast<void (*)(long, long, int)>(&lift_c_png_handle_bKGD));
