#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_009682c0(long, undefined4);
extern "C" int FUN_00968ab8(long param_1,undefined8 param_2,uint *param_3,ulong *param_4,int param_5) LIFT_C_LABEL("FUN_00968ab8");
// png_handle_iCCP @ 0x9698c8

void lift_c_png_handle_iCCP(long param_1,long param_2,uint param_3) LIFT_C_LABEL("png_handle_iCCP");
void lift_c_png_handle_iCCP(long param_1,long param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  long lVar3;
  uint uVar4;
  int iVar5;
  ulong uVar6;
  void *__dest;
  char *pcVar7;
  ulong uVar8;
  void *__dest_00;
  uint local_4f4;
  ulong local_4f0;
  char local_4e8 [88];
  byte local_490;
  byte local_48f;
  byte local_48e;
  byte local_48d;
  byte local_410;
  byte local_40f;
  byte local_40e;
  byte local_40d;
  undefined1 auStack_408 [1024];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  local_4f4 = param_3;
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) & 6) != 0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    goto LAB_0096996c;
  }
  if (param_3 < 9) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"too short");
    goto LAB_0096996c;
  }
  if ((short)*(ushort *)(param_1 + 0x55a) < 0) {
    png_crc_finish(param_1,param_3);
    goto LAB_0096996c;
  }
  if ((*(ushort *)(param_1 + 0x55a) >> 2 & 1) == 0) {
    if (param_3 < 0x51) {
      png_crc_read(param_1,local_4e8);
      local_4f4 = local_4f4 - param_3;
    }
    else {
      png_crc_read(param_1,local_4e8);
      local_4f4 = local_4f4 - 0x51;
      param_3 = 0x51;
    }
    if (local_4e8[0] == '\0') {
      pcVar7 = (char *)("bad keyword");
      goto LAB_0096993c;
    }
    pcVar7 = (char *)(local_4e8);
    uVar1 = 0;
    do {
      uVar4 = uVar1;
      pcVar7 = (char *)(pcVar7 + 1);
      uVar1 = uVar4 + 1;
      if ((param_3 <= uVar1) || (0x4f < uVar1)) {
        if (0x4e < uVar4) {
          pcVar7 = (char *)("bad keyword");
          goto LAB_0096993c;
        }
        break;
      }
    } while (*pcVar7 != '\0');
    uVar2 = uVar4 + 2;
    if ((param_3 <= uVar2) || (local_4e8[uVar2] != '\0')) {
      pcVar7 = (char *)("bad compression method");
      goto LAB_0096993c;
    }
    iVar5 = FUN_009682c0(param_1,0x69434350);
    if (iVar5 != 0) {
      pcVar7 = (char *)(*(char **)(param_1 + 0x1a8));
      goto LAB_0096993c;
    }
    local_4f0 = 0x84;
    *(char **)(param_1 + 0x178) = local_4e8 + (uVar4 + 3);
    *(uint *)(param_1 + 0x180) = (param_3 - 2) - uVar1;
    if (*(int *)(param_1 + 0x170) != *(int *)(param_1 + 0x250)) {
      *(undefined4 *)(param_1 + 0x170) = 0;
      *(char **)(param_1 + 0x1a8) = "zstream unclaimed";
      pcVar7 = (char *)("zstream unclaimed");
      goto LAB_0096993c;
    }
    *(undefined4 *)(param_1 + 0x198) = 0;
    *(byte **)(param_1 + 400) = &local_490;
    FUN_00968ab8((long)(param_1), (undefined8)(auStack_408), (uint *)(&local_4f4), (ulong *)(&local_4f0), (int)(0));
    if (local_4f0 != 0) {
LAB_00969c24:
      pcVar7 = (char *)(*(char **)(param_1 + 0x1a8));
      *(undefined4 *)(param_1 + 0x170) = 0;
      goto LAB_0096993c;
    }
    lVar3 = param_1 + 0x510;
    uVar1 = (uint)local_48f * 0x10000 + (uint)local_490 * 0x1000000 + (uint)local_48d +
            (uint)local_48e * 0x100;
    iVar5 = png_icc_check_length(param_1,lVar3,local_4e8);
    if ((iVar5 == 0) ||
       (iVar5 = png_icc_check_header
                          (param_1,lVar3,local_4e8,uVar1,&local_490,*(undefined1 *)(param_1 + 0x2af)
                          ), iVar5 == 0)) {
LAB_00969b78:
      pcVar7 = (char *)0x0;
      *(undefined4 *)(param_1 + 0x170) = 0;
      goto LAB_0096993c;
    }
    uVar6 = (ulong)uVar1;
    __dest_00 = *(void **)(param_1 + 0x4d0);
    if (__dest_00 == (void *)0x0) {
LAB_00969dc8:
      __dest_00 = (void *)png_malloc_base(param_1,uVar6);
      if (__dest_00 == (void *)0x0) {
        *(undefined4 *)(param_1 + 0x170) = 0;
        pcVar7 = (char *)("out of memory");
        goto LAB_0096993c;
      }
      *(void **)(param_1 + 0x4d0) = __dest_00;
      *(ulong *)(param_1 + 0x4d8) = uVar6;
    }
    else if (*(ulong *)(param_1 + 0x4d8) < uVar6) {
      *(undefined8 *)(param_1 + 0x4d0) = 0;
      *(undefined8 *)(param_1 + 0x4d8) = 0;
      png_free(param_1,__dest_00);
      goto LAB_00969dc8;
    }
    memcpy(__dest_00,&local_490,0x84);
    uVar8 = (ulong)(((uint)local_40f * 0x10000 + (uint)local_410 * 0x1000000 + (uint)local_40d +
                    (uint)local_40e * 0x100) * 0xc);
    local_4f0 = uVar8;
    if (*(int *)(param_1 + 0x170) == *(int *)(param_1 + 0x250)) {
      *(long *)(param_1 + 400) = (long)__dest_00 + 0x84;
      *(undefined4 *)(param_1 + 0x198) = 0;
      FUN_00968ab8((long)(param_1), (undefined8)(auStack_408), (uint *)(&local_4f4), (ulong *)(&local_4f0), (int)(0));
    }
    else {
      *(char **)(param_1 + 0x1a8) = "zstream unclaimed";
    }
    if (local_4f0 != 0) goto LAB_00969c24;
    iVar5 = png_icc_check_tag_table(param_1,lVar3,local_4e8,uVar1,__dest_00);
    if (iVar5 == 0) goto LAB_00969b78;
    local_4f0 = (uVar6 - 0x84) - uVar8;
    if (*(int *)(param_1 + 0x170) == *(int *)(param_1 + 0x250)) {
      *(ulong *)(param_1 + 400) = (long)__dest_00 + uVar8 + 0x84;
      *(undefined4 *)(param_1 + 0x198) = 0;
      FUN_00968ab8((long)(param_1), (undefined8)(auStack_408), (uint *)(&local_4f4), (ulong *)(&local_4f0), (int)(1));
    }
    else {
      *(char **)(param_1 + 0x1a8) = "zstream unclaimed";
    }
    if (local_4f4 == 0) {
      if (local_4f0 != 0) {
LAB_00969ce0:
        *(undefined4 *)(param_1 + 0x170) = 0;
        pcVar7 = (char *)("truncated");
        goto LAB_0096993c;
      }
    }
    else {
      if ((*(uint *)(param_1 + 0x168) >> 0x14 & 1) == 0) {
        *(undefined4 *)(param_1 + 0x170) = 0;
        pcVar7 = (char *)("extra compressed data");
        goto LAB_0096993c;
      }
      if (local_4f0 != 0) goto LAB_00969ce0;
      png_chunk_warning(param_1,"extra compressed data");
    }
    png_crc_finish(param_1,local_4f4);
    png_icc_set_sRGB(param_1,lVar3,__dest_00,*(undefined8 *)(param_1 + 0x1d8));
    if (param_2 == 0) {
LAB_00969d84:
      *(undefined4 *)(param_1 + 0x170) = 0;
      goto LAB_0096996c;
    }
    png_free_data(param_1,param_2,0x10,0);
    __dest = (void *)png_malloc_base(param_1,uVar2);
    *(void **)(param_2 + 0x80) = __dest;
    if (__dest != (void *)0x0) {
      memcpy(__dest,local_4e8,(ulong)uVar2);
      *(void **)(param_2 + 0x88) = __dest_00;
      uVar4 = *(uint *)(param_2 + 0x11c);
      uVar2 = *(uint *)(param_2 + 8);
      *(uint *)(param_2 + 0x90) = uVar1;
      *(undefined8 *)(param_1 + 0x4d0) = 0;
      *(uint *)(param_2 + 0x11c) = uVar4 | 0x10;
      *(uint *)(param_2 + 8) = uVar2 | 0x1000;
      png_colorspace_sync(param_1,param_2);
      goto LAB_00969d84;
    }
    *(ushort *)(param_1 + 0x55a) = *(ushort *)(param_1 + 0x55a) | 0x8000;
    pcVar7 = (char *)("out of memory");
    png_colorspace_sync(param_1,param_2);
    *(undefined4 *)(param_1 + 0x170) = 0;
  }
  else {
    pcVar7 = (char *)("too many profiles");
LAB_0096993c:
    png_crc_finish(param_1,local_4f4);
  }
  *(ushort *)(param_1 + 0x55a) = *(ushort *)(param_1 + 0x55a) | 0x8000;
  png_colorspace_sync(param_1,param_2);
  if (pcVar7 != (char *)0x0) {
    png_chunk_benign_error(param_1,pcVar7);
  }
LAB_0096996c:
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_iCCP_8698c8(0x8698c8UL, (void *)static_cast<void (*)(long, long, uint)>(&lift_c_png_handle_iCCP));
