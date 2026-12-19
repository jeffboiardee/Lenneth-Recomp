#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" unsigned long FUN_009685d4(long param_1,int param_2,uint param_3,long *param_4) LIFT_C_LABEL("FUN_009685d4");
// png_handle_zTXt @ 0x96b240

void lift_c_png_handle_zTXt(long param_1,undefined8 param_2,uint param_3) LIFT_C_LABEL("png_handle_zTXt");
void lift_c_png_handle_zTXt(long param_1,undefined8 param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  ulong uVar5;
  char *pcVar6;
  ulong uVar7;
  char *pcVar8;
  undefined4 local_38 [2];
  long local_30;
  long local_28;
  undefined8 local_20;
  undefined8 local_18;
  undefined8 local_10;
  undefined8 local_8;
  
  iVar2 = *(int *)(param_1 + 0x49c);
  uVar7 = (ulong)param_3;
  if (iVar2 != 0) {
    if (iVar2 == 1) {
      png_crc_finish(param_1,param_3);
      return;
    }
    *(int *)(param_1 + 0x49c) = iVar2 + -1;
    if (iVar2 + -1 == 1) {
      png_crc_finish(param_1,param_3);
      png_chunk_benign_error(param_1,"no space in chunk cache");
      return;
    }
  }
  uVar1 = *(uint *)(param_1 + 0x164);
  if ((uVar1 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((uVar1 >> 2 & 1) == 0) {
    pcVar8 = (char *)(*(char **)(param_1 + 0x4d0));
    if (pcVar8 != (char *)0x0) goto LAB_0096b298;
LAB_0096b35c:
    pcVar8 = (char *)png_malloc_base(param_1,uVar7);
    if (pcVar8 == (char *)0x0) {
      png_crc_finish(param_1,uVar7);
      png_chunk_benign_error(param_1,"out of memory");
      return;
    }
    *(char **)(param_1 + 0x4d0) = pcVar8;
    *(ulong *)(param_1 + 0x4d8) = uVar7;
  }
  else {
    pcVar8 = (char *)(*(char **)(param_1 + 0x4d0));
    *(uint *)(param_1 + 0x164) = uVar1 | 8;
    if (pcVar8 == (char *)0x0) goto LAB_0096b35c;
LAB_0096b298:
    if (*(ulong *)(param_1 + 0x4d8) < uVar7) {
      *(undefined8 *)(param_1 + 0x4d0) = 0;
      *(undefined8 *)(param_1 + 0x4d8) = 0;
      png_free(param_1,pcVar8);
      goto LAB_0096b35c;
    }
  }
  png_crc_read(param_1,pcVar8,uVar7);
  iVar2 = png_crc_finish(param_1,0);
  if (iVar2 != 0) {
    return;
  }
  if ((param_3 != 0) && (*pcVar8 != '\0')) {
    uVar5 = 0;
    pcVar6 = (char *)(pcVar8);
    do {
      pcVar6 = (char *)(pcVar6 + 1);
      uVar3 = (uint)uVar5;
      uVar1 = uVar3 + 1;
      uVar5 = (ulong)uVar1;
      if (uVar1 == param_3) {
        uVar5 = uVar7;
        break;
      }
    } while (*pcVar6 != '\0');
    if (uVar3 < 0x4f) {
      iVar2 = (int)uVar5;
      if (param_3 < iVar2 + 3U) {
        pcVar8 = (char *)("truncated");
      }
      else if (pcVar8[iVar2 + 1] == '\0') {
        iVar4 = FUN_009685d4(param_1,uVar7,iVar2 + 2U);
        if (iVar4 == 1) {
          local_30 = *(long *)(param_1 + 0x4d0);
          *(undefined1 *)(local_30 + (ulong)(iVar2 + 2U) + -1) = 0;
          local_28 = local_30 + uVar5 + 2;
          local_38[0] = 0;
          local_20 = 0xffffffffffffffff;
          local_18 = 0;
          local_10 = 0;
          local_8 = 0;
          iVar2 = png_set_text_2(param_1,param_2,local_38,1);
          if (iVar2 == 0) {
            return;
          }
          pcVar8 = (char *)("insufficient memory");
        }
        else {
          pcVar8 = (char *)(*(char **)(param_1 + 0x1a8));
          if (pcVar8 == (char *)0x0) {
            return;
          }
        }
      }
      else {
        pcVar8 = (char *)("unknown compression type");
      }
      goto LAB_0096b32c;
    }
  }
  pcVar8 = (char *)("bad keyword");
LAB_0096b32c:
  png_chunk_benign_error(param_1,pcVar8);
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_zTXt_86b240(0x86b240UL, (void *)static_cast<void (*)(long, undefined8, uint)>(&lift_c_png_handle_zTXt));
