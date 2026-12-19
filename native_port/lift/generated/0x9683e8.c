#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009683e8 @ 0x9683e8

/* WARNING: Removing unreachable block (ram,0x00968548) */

unsigned long FUN_009683e8(long param_1,int param_2,undefined8 param_3,int *param_4,long param_5,
                 long *param_6) LIFT_C_LABEL("FUN_009683e8");
unsigned long FUN_009683e8(long param_1,int param_2,undefined8 param_3,int *param_4,long param_5,
                 long *param_6)

{
  ulong uVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  ulong uVar6;
  long lVar7;
  undefined1 auStack_408 [1024];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (*(int *)(param_1 + 0x170) == param_2) {
    lVar7 = *param_6;
    iVar4 = *param_4;
    *(undefined8 *)(param_1 + 0x178) = param_3;
    *(undefined4 *)(param_1 + 0x180) = 0;
    *(undefined4 *)(param_1 + 0x198) = 0;
    if (param_5 == 0) {
      uVar6 = 0;
      iVar5 = 0;
      while( true ) {
        uVar6 = lVar7 + uVar6;
        *(int *)(param_1 + 0x180) = iVar5 + iVar4;
        *(undefined1 **)(param_1 + 400) = auStack_408;
        if (uVar6 < 0x400) {
          lVar7 = 0;
          *(int *)(param_1 + 0x198) = (int)uVar6;
          iVar4 = inflate(param_1 + 0x178,4);
        }
        else {
          lVar7 = uVar6 - 0x400;
          *(undefined4 *)(param_1 + 0x198) = 0x400;
          uVar3 = 4;
          if (lVar7 != 0) {
            uVar3 = 0;
          }
          iVar4 = inflate(param_1 + 0x178,uVar3);
        }
        if (iVar4 != 0) break;
        iVar5 = *(int *)(param_1 + 0x180);
        iVar4 = 0;
        uVar6 = (ulong)*(uint *)(param_1 + 0x198);
      }
      *(undefined8 *)(param_1 + 400) = 0;
      lVar7 = lVar7 + (ulong)*(uint *)(param_1 + 0x198);
      iVar5 = *(int *)(param_1 + 0x180);
    }
    else {
      *(long *)(param_1 + 400) = param_5;
      uVar2 = 0;
      iVar5 = 0;
      while( true ) {
        uVar6 = lVar7 + (ulong)uVar2;
        uVar3 = (undefined4)uVar6;
        uVar1 = uVar6;
        if (0xfffffffe < uVar6) {
          uVar3 = 0xffffffff;
          uVar1 = 0xffffffff;
        }
        lVar7 = uVar6 - uVar1;
        *(int *)(param_1 + 0x180) = iVar5 + iVar4;
        *(undefined4 *)(param_1 + 0x198) = uVar3;
        uVar3 = 4;
        if (lVar7 != 0) {
          uVar3 = 0;
        }
        iVar4 = inflate(param_1 + 0x178,uVar3);
        if (iVar4 != 0) break;
        iVar5 = *(int *)(param_1 + 0x180);
        iVar4 = 0;
        uVar2 = *(uint *)(param_1 + 0x198);
      }
      iVar5 = *(int *)(param_1 + 0x180);
      lVar7 = lVar7 + (ulong)*(uint *)(param_1 + 0x198);
    }
    if (lVar7 != 0) {
      *param_6 = *param_6 - lVar7;
    }
    if (iVar5 != 0) {
      *param_4 = *param_4 - iVar5;
    }
    png_zstream_error(param_1,iVar4);
  }
  else {
    iVar4 = -2;
    *(char **)(param_1 + 0x1a8) = "zstream unclaimed";
  }
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar4;
}


static lift_fn_register lift_reg_FUN_009683e8(0x8683e8UL, (void *)static_cast<unsigned long (*)(long, int, undefined8, int *, long, long *)>(&FUN_009683e8));
