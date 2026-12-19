#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" unsigned long FUN_009685d4(long param_1,int param_2,uint param_3,long *param_4) LIFT_C_LABEL("FUN_009685d4");
// png_handle_iTXt @ 0x96b488

void lift_c_png_handle_iTXt(long param_1,undefined8 param_2,uint param_3) LIFT_C_LABEL("png_handle_iTXt");
void lift_c_png_handle_iTXt(long param_1,undefined8 param_2,uint param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  ulong uVar8;
  char *pcVar9;
  ulong local_40;
  undefined4 local_38 [2];
  char *local_30;
  char *local_28;
  undefined8 local_20;
  ulong local_18;
  char *local_10;
  char *local_8;
  
  iVar3 = *(int *)(param_1 + 0x49c);
  if (iVar3 != 0) {
    if (iVar3 == 1) {
      png_crc_finish(param_1,param_3);
      return;
    }
    *(int *)(param_1 + 0x49c) = iVar3 + -1;
    if (iVar3 + -1 == 1) {
      png_crc_finish(param_1,param_3);
      png_chunk_benign_error(param_1,"no space in chunk cache");
      return;
    }
  }
  uVar6 = *(uint *)(param_1 + 0x164);
  if ((uVar6 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((uVar6 >> 2 & 1) == 0) {
    pcVar9 = (char *)(*(char **)(param_1 + 0x4d0));
    uVar8 = (ulong)(param_3 + 1);
    if (pcVar9 != (char *)0x0) goto LAB_0096b4e4;
LAB_0096b5b4:
    pcVar9 = (char *)png_malloc_base(param_1,uVar8);
    if (pcVar9 == (char *)0x0) {
      png_chunk_warning(param_1,"insufficient memory to read chunk");
      png_crc_finish(param_1,param_3);
      png_chunk_benign_error(param_1,"out of memory");
      return;
    }
    *(char **)(param_1 + 0x4d0) = pcVar9;
    *(ulong *)(param_1 + 0x4d8) = uVar8;
  }
  else {
    pcVar9 = (char *)(*(char **)(param_1 + 0x4d0));
    *(uint *)(param_1 + 0x164) = uVar6 | 8;
    uVar8 = (ulong)(param_3 + 1);
    if (pcVar9 == (char *)0x0) goto LAB_0096b5b4;
LAB_0096b4e4:
    if (*(ulong *)(param_1 + 0x4d8) < uVar8) {
      *(undefined8 *)(param_1 + 0x4d0) = 0;
      *(undefined8 *)(param_1 + 0x4d8) = 0;
      png_free(param_1,pcVar9);
      goto LAB_0096b5b4;
    }
  }
  png_crc_read(param_1,pcVar9,param_3);
  iVar3 = png_crc_finish(param_1,0);
  if (iVar3 != 0) {
    return;
  }
  if ((param_3 != 0) && (*pcVar9 != '\0')) {
    pcVar7 = (char *)(pcVar9);
    uVar6 = 0;
    do {
      uVar5 = uVar6;
      pcVar7 = (char *)(pcVar7 + 1);
      uVar6 = uVar5 + 1;
      uVar4 = param_3;
      if (uVar6 == param_3) break;
      uVar4 = uVar6;
    } while (*pcVar7 != '\0');
    if (uVar5 < 0x4f) {
      if (param_3 < uVar4 + 5) {
LAB_0096b5ec:
        pcVar7 = (char *)("truncated");
        goto LAB_0096b580;
      }
      cVar1 = pcVar9[uVar4 + 1];
      if ((cVar1 != '\0') && ((cVar1 != '\x01' || (pcVar9[uVar4 + 2] != '\0')))) {
        pcVar7 = (char *)("bad compression info");
        goto LAB_0096b580;
      }
      bVar2 = cVar1 != '\0';
      uVar4 = uVar4 + 3;
      uVar6 = uVar4;
      if (uVar4 < param_3) {
        cVar1 = pcVar9[uVar4];
        while (cVar1 != '\0') {
          uVar6 = uVar6 + 1;
          if (param_3 <= uVar6) break;
          cVar1 = pcVar9[uVar6];
        }
      }
      uVar6 = uVar6 + 1;
      uVar5 = uVar6;
      if ((uVar6 < param_3) && (pcVar9[uVar6] != '\0')) {
        do {
          uVar5 = uVar5 + 1;
          if (param_3 <= uVar5) break;
        } while (pcVar9[uVar5] != '\0');
      }
      uVar5 = uVar5 + 1;
      if (bVar2 < (uVar5 <= param_3)) {
        local_40 = (ulong)(param_3 - uVar5);
LAB_0096b77c:
        local_38[0] = 2;
        if (!bVar2) {
          local_38[0] = 1;
        }
        pcVar9[uVar5 + local_40] = '\0';
      }
      else {
        if ((param_3 <= uVar5) || (!bVar2)) goto LAB_0096b5ec;
        local_40 = 0xffffffffffffffff;
        iVar3 = FUN_009685d4(param_1,param_3,uVar5);
        if (iVar3 == 1) {
          pcVar9 = (char *)(*(char **)(param_1 + 0x4d0));
          goto LAB_0096b77c;
        }
        pcVar7 = (char *)(*(char **)(param_1 + 0x1a8));
        if (pcVar7 != (char *)0x0) goto LAB_0096b580;
        local_38[0] = 2;
        pcVar9[(ulong)uVar5 - 1] = '\0';
      }
      local_10 = (char *)(pcVar9 + uVar4);
      local_8 = (char *)(pcVar9 + uVar6);
      local_28 = (char *)(pcVar9 + uVar5);
      local_20 = 0;
      local_18 = local_40;
      local_30 = (char *)(pcVar9);
      iVar3 = png_set_text_2(param_1,param_2,local_38,1);
      if (iVar3 == 0) {
        return;
      }
      pcVar7 = (char *)("insufficient memory");
      goto LAB_0096b580;
    }
  }
  pcVar7 = (char *)("bad keyword");
LAB_0096b580:
  png_chunk_benign_error(param_1,pcVar7);
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_iTXt_86b488(0x86b488UL, (void *)static_cast<void (*)(long, undefined8, uint)>(&lift_c_png_handle_iTXt));
