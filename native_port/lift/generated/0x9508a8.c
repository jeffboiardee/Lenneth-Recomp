#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009508a8 @ 0x9508a8

unsigned long FUN_009508a8(undefined8 param_1,long param_2,undefined8 param_3,ulong param_4,
                 undefined8 param_5) LIFT_C_LABEL("FUN_009508a8");
unsigned long FUN_009508a8(undefined8 param_1,long param_2,undefined8 param_3,ulong param_4,
                 undefined8 param_5)

{
  uint uVar1;
  long lVar2;
  undefined8 uVar3;
  long lVar4;
  ulong uVar5;
  undefined4 uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined1 auStack_e8 [24];
  undefined1 auStack_d0 [200];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (param_2 != 0) {
    *(ushort *)(param_2 + 0x4a) = *(ushort *)(param_2 + 0x4a) | 0x8000;
  }
  lVar2 = (decltype(lVar2))png_safecat(auStack_d0,0xc4,0,"profile \'");
  uVar3 = (decltype(uVar3))png_safecat(auStack_d0,lVar2 + 0x4f,lVar2,param_3);
  lVar2 = (decltype(lVar2))png_safecat(auStack_d0,0xc4,uVar3,&DAT_00a65568);
  uVar5 = param_4 >> 0x18;
  if (((uVar5 == 0x20) || (uVar5 - 0x30 < 10)) || ((uVar5 & 0xffffffffffffffdf) - 0x41 < 0x1a)) {
    uVar5 = param_4 >> 0x10 & 0xff;
    if (((uVar5 == 0x20) || (uVar5 - 0x30 < 10)) || ((param_4 >> 0x10 & 0xdf) - 0x41 < 0x1a)) {
      uVar5 = param_4 >> 8 & 0xff;
      if ((((uVar5 == 0x20) || (uVar5 - 0x30 < 10)) || ((param_4 >> 8 & 0xdf) - 0x41 < 0x1a)) &&
         ((((param_4 & 0xff) == 0x20 || ((param_4 & 0xff) - 0x30 < 10)) ||
          ((param_4 & 0xdf) - 0x41 < 0x1a)))) {
        uVar7 = (uint)(param_4 >> 0x18) & 0xff;
        uVar8 = (uint)(param_4 >> 0x10) & 0xff;
        uVar1 = (uint)(param_4 >> 8) & 0xff;
        if (0x5e < uVar7 - 0x20) {
          uVar7 = 0x3f;
        }
        uVar9 = (uint)param_4 & 0xff;
        if (0x5e < uVar8 - 0x20) {
          uVar8 = 0x3f;
        }
        if (0x5e < uVar1 - 0x20) {
          uVar1 = 0x3f;
        }
        auStack_d0[lVar2] = 0x27;
        if (0x5e < uVar9 - 0x20) {
          uVar9 = 0x3f;
        }
        auStack_d0[lVar2 + 1] = (char)uVar7;
        auStack_d0[lVar2 + 6] = 0x3a;
        lVar4 = lVar2 + 8;
        auStack_d0[lVar2 + 2] = (char)uVar8;
        auStack_d0[lVar2 + 3] = (char)uVar1;
        auStack_d0[lVar2 + 4] = (char)uVar9;
        auStack_d0[lVar2 + 5] = 0x27;
        auStack_d0[lVar2 + 7] = 0x20;
        goto LAB_009509ac;
      }
    }
  }
  uVar3 = (decltype(uVar3))png_format_number(auStack_e8,auStack_d0,3,param_4);
  uVar3 = (decltype(uVar3))png_safecat(auStack_d0,0xc4,lVar2,uVar3);
  lVar4 = (decltype(lVar4))png_safecat(auStack_d0,0xc4,uVar3,&DAT_00a65570);
LAB_009509ac:
  png_safecat(auStack_d0,0xc4,lVar4,param_5);
  uVar6 = 2;
  if (param_2 == 0) {
    uVar6 = 1;
  }
  png_chunk_report(param_1,auStack_d0,uVar6);
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}


static lift_fn_register lift_reg_FUN_009508a8(0x8508a8UL, (void *)static_cast<unsigned long (*)(undefined8, long, undefined8, ulong, undefined8)>(&FUN_009508a8));
