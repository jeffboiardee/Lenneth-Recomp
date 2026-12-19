#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_IDAT_data @ 0x96c6d8

void lift_c_png_read_IDAT_data(long param_1,long param_2,ulong param_3) LIFT_C_LABEL("png_read_IDAT_data");
void lift_c_png_read_IDAT_data(long param_1,long param_2,ulong param_3)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  long lVar5;
  ulong uVar6;
  undefined1 auStack_408 [1024];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (param_2 == 0) {
    param_3 = 0;
  }
  *(long *)(param_1 + 400) = param_2;
  *(undefined4 *)(param_1 + 0x198) = 0;
  do {
    if (*(int *)(param_1 + 0x180) == 0) {
      uVar1 = *(uint *)(param_1 + 0x290);
      while (uVar1 == 0) {
        png_crc_finish(param_1,0);
        uVar1 = (decltype(uVar1))png_read_chunk_header(param_1);
        *(uint *)(param_1 + 0x290) = uVar1;
        if (*(int *)(param_1 + 0x250) != 0x49444154) goto LAB_0096c768;
      }
      lVar5 = *(long *)(param_1 + 0x4d0);
      if (*(uint *)(param_1 + 0x4e0) < uVar1) {
        uVar1 = *(uint *)(param_1 + 0x4e0);
      }
      uVar6 = (ulong)uVar1;
      if (lVar5 == 0) {
LAB_0096c854:
        lVar5 = (decltype(lVar5))png_malloc_base(param_1,uVar6);
        if (lVar5 == 0) {
                    /* WARNING: Subroutine does not return */
          png_chunk_error(param_1,"insufficient memory to read chunk");
        }
        *(long *)(param_1 + 0x4d0) = lVar5;
        *(ulong *)(param_1 + 0x4d8) = uVar6;
      }
      else if (*(ulong *)(param_1 + 0x4d8) < uVar6) {
        *(undefined8 *)(param_1 + 0x4d0) = 0;
        *(undefined8 *)(param_1 + 0x4d8) = 0;
        png_free(param_1,lVar5);
        goto LAB_0096c854;
      }
      png_crc_read(param_1,lVar5,uVar1);
      *(long *)(param_1 + 0x178) = lVar5;
      *(uint *)(param_1 + 0x180) = uVar1;
      *(uint *)(param_1 + 0x290) = *(int *)(param_1 + 0x290) - uVar1;
    }
    if (param_2 != 0) {
      uVar4 = (undefined4)param_3;
      if (0xfffffffe < param_3) {
        uVar4 = 0xffffffff;
      }
      *(undefined4 *)(param_1 + 0x198) = uVar4;
      uVar6 = param_3;
      if (0xfffffffe < param_3) {
        uVar6 = 0xffffffff;
      }
      iVar2 = inflate(param_1 + 0x178,0);
      uVar1 = *(uint *)(param_1 + 0x198);
      *(undefined4 *)(param_1 + 0x198) = 0;
      param_3 = (param_3 + uVar1) - uVar6;
      if (iVar2 != 1) goto LAB_0096c804;
LAB_0096c8ac:
      *(undefined8 *)(param_1 + 400) = 0;
      *(uint *)(param_1 + 0x164) = *(uint *)(param_1 + 0x164) | 8;
      *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) | 8;
      if ((*(int *)(param_1 + 0x180) != 0) || (*(int *)(param_1 + 0x290) != 0)) {
        png_chunk_benign_error(param_1,"Extra compressed data");
      }
      if (param_3 != 0) {
        if (param_2 != 0) {
LAB_0096c768:
                    /* WARNING: Subroutine does not return */
          png_error(param_1,"Not enough image data");
        }
        pcVar3 = (char *)("Too much image data");
LAB_0096c8ec:
        png_chunk_benign_error(param_1,pcVar3);
      }
      break;
    }
    *(undefined1 **)(param_1 + 400) = auStack_408;
    *(undefined4 *)(param_1 + 0x198) = 0x400;
    iVar2 = inflate(param_1 + 0x178,0);
    uVar1 = *(uint *)(param_1 + 0x198);
    *(undefined4 *)(param_1 + 0x198) = 0;
    param_3 = param_3 + (0x400 - (ulong)uVar1);
    if (iVar2 == 1) goto LAB_0096c8ac;
LAB_0096c804:
    if (iVar2 != 0) {
      png_zstream_error(param_1);
      pcVar3 = (char *)(*(char **)(param_1 + 0x1a8));
      if (param_2 != 0) {
                    /* WARNING: Subroutine does not return */
        png_chunk_error();
      }
      goto LAB_0096c8ec;
    }
  } while (param_3 != 0);
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_IDAT_data_86c6d8(0x86c6d8UL, (void *)static_cast<void (*)(long, long, ulong)>(&lift_c_png_read_IDAT_data));
