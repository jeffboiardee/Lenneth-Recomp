#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" unsigned long FUN_009683e8(long param_1,int param_2,undefined8 param_3,int *param_4,long param_5,
                 long *param_6) LIFT_C_LABEL("FUN_009683e8");
// FUN_009685d4 @ 0x9685d4

unsigned long FUN_009685d4(long param_1,int param_2,uint param_3,long *param_4) LIFT_C_LABEL("FUN_009685d4");
unsigned long FUN_009685d4(long param_1,int param_2,uint param_3,long *param_4)

{
  long lVar1;
  undefined4 uVar2;
  int iVar3;
  void *__dest;
  undefined4 uVar4;
  ulong uVar5;
  undefined8 uVar6;
  ulong uVar7;
  long lVar8;
  long lVar9;
  int local_4c;
  undefined1 local_48;
  undefined1 local_47;
  undefined1 local_46;
  undefined1 local_45;
  long local_8;
  
  uVar7 = *(ulong *)(param_1 + 0x4a0);
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  uVar5 = (ulong)(param_3 + 1);
  if (uVar7 - 1 < 0xfffffffffffffffd || uVar7 == 0xfffffffffffffffe) {
    if (uVar7 < uVar5) {
      png_zstream_error(param_1,0xfffffffc);
      iVar3 = -4;
      goto LAB_009686d8;
    }
    lVar8 = uVar7 - uVar5;
    if (lVar8 == -1) goto LAB_00968638;
LAB_00968718:
    iVar3 = *(int *)(param_1 + 0x170);
    *param_4 = lVar8;
    uVar2 = *(undefined4 *)(param_1 + 0x250);
  }
  else {
    lVar8 = -uVar5 + -1;
    if (-uVar5 != 0) goto LAB_00968718;
LAB_00968638:
    iVar3 = *(int *)(param_1 + 0x170);
    uVar2 = *(undefined4 *)(param_1 + 0x250);
  }
  if (iVar3 != 0) {
    local_48 = (undefined1)((uint)iVar3 >> 0x18);
    local_47 = (undefined1)((uint)iVar3 >> 0x10);
    local_46 = (undefined1)((uint)iVar3 >> 8);
    local_45 = (undefined1)iVar3;
    png_safecat(&local_48,0x40,4," using zstream");
    png_chunk_warning(param_1,&local_48);
    *(undefined4 *)(param_1 + 0x170) = 0;
  }
  lVar8 = param_1 + 0x178;
  *(undefined8 *)(param_1 + 0x178) = 0;
  *(undefined4 *)(param_1 + 0x180) = 0;
  *(undefined8 *)(param_1 + 400) = 0;
  uVar4 = 0xf;
  if ((*(byte *)(param_1 + 0x400) >> 2 & 3) != 3) {
    uVar4 = 0;
  }
  *(undefined4 *)(param_1 + 0x198) = 0;
  if ((*(uint *)(param_1 + 0x168) >> 1 & 1) == 0) {
    iVar3 = inflateInit2_(lVar8,uVar4,"1.2.8",0x70);
    if (iVar3 != 0) goto LAB_009687a0;
    *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) | 2;
  }
  else {
    iVar3 = inflateReset2(lVar8,uVar4);
    if (iVar3 != 0) {
LAB_009687a0:
      png_zstream_error(param_1,iVar3);
      if (iVar3 == 1) {
        iVar3 = -7;
      }
      goto LAB_009686d8;
    }
  }
  uVar5 = (ulong)param_3;
  *(undefined4 *)(param_1 + 0x170) = uVar2;
  local_4c = param_2 - param_3;
  iVar3 = FUN_009683e8((long)(param_1), (int)(*(undefined4 *)(param_1 + 0x250)), (undefined8)(*(long *)(param_1 + 0x4d0) + uVar5), (int *)(&local_4c), (long)(0), (long *)(param_4));
  if (iVar3 == 1) {
    iVar3 = inflateReset(lVar8);
    if (iVar3 == 0) {
      lVar9 = *param_4;
      lVar1 = uVar5 + lVar9;
      lVar8 = lVar1 + 1;
      __dest = (void *)png_malloc_base(param_1,lVar8);
      if (__dest == (void *)0x0) {
        iVar3 = -4;
        png_zstream_error(param_1,0xfffffffc);
      }
      else {
        iVar3 = FUN_009683e8((long)(param_1), (int)(*(undefined4 *)(param_1 + 0x250)), (undefined8)(*(long *)(param_1 + 0x4d0) + uVar5), (int *)(&local_4c), (long)((long)__dest + uVar5), (long *)(param_4));
        if (iVar3 == 1) {
          if (lVar9 == *param_4) {
            *(undefined1 *)((long)__dest + lVar1) = 0;
            if (param_3 != 0) {
              __dest = memcpy(__dest,*(void **)(param_1 + 0x4d0),uVar5);
            }
            uVar6 = *(undefined8 *)(param_1 + 0x4d0);
            *(void **)(param_1 + 0x4d0) = __dest;
            *(long *)(param_1 + 0x4d8) = lVar8;
            png_free(param_1,uVar6);
            if (param_2 - param_3 != local_4c) {
              png_chunk_benign_error(param_1,"extra compressed data");
            }
            goto LAB_009686d0;
          }
          iVar3 = -7;
        }
        else if (iVar3 == 0) {
          iVar3 = -7;
        }
        png_free(param_1,__dest);
      }
    }
    else {
      iVar3 = -7;
      png_zstream_error(param_1,1);
    }
  }
  else if (iVar3 == 0) {
    iVar3 = -7;
  }
LAB_009686d0:
  *(undefined4 *)(param_1 + 0x170) = 0;
LAB_009686d8:
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}


static lift_fn_register lift_reg_FUN_009685d4(0x8685d4UL, (void *)static_cast<unsigned long (*)(long, int, uint, long *)>(&FUN_009685d4));
