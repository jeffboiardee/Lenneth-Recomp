#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_icc_check_length @ 0x951f04

unsigned long lift_c_png_icc_check_length(undefined8 param_1,long param_2,undefined8 param_3,uint param_4) LIFT_C_LABEL("png_icc_check_length");
unsigned long lift_c_png_icc_check_length(undefined8 param_1,long param_2,undefined8 param_3,uint param_4)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined1 auStack_e8 [24];
  undefined1 auStack_d0 [200];
  long local_8;
  
  uVar3 = 1;
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (param_4 < 0x84) {
    if (param_2 == 0) {
      lVar1 = (decltype(lVar1))png_safecat(auStack_d0,0xc4,0,"profile \'");
      uVar3 = (decltype(uVar3))png_safecat(auStack_d0,lVar1 + 0x4f,lVar1,param_3);
      uVar3 = (decltype(uVar3))png_safecat(auStack_d0,0xc4,uVar3,&DAT_00a65568);
      uVar2 = (decltype(uVar2))png_format_number(auStack_e8,auStack_d0,3,param_4);
      uVar3 = (decltype(uVar3))png_safecat(auStack_d0,0xc4,uVar3,uVar2);
      uVar3 = (decltype(uVar3))png_safecat(auStack_d0,0xc4,uVar3,&DAT_00a65570);
      png_safecat(auStack_d0,0xc4,uVar3,"too short");
      uVar2 = 1;
    }
    else {
      *(ushort *)(param_2 + 0x4a) = *(ushort *)(param_2 + 0x4a) | 0x8000;
      lVar1 = (decltype(lVar1))png_safecat(auStack_d0,0xc4,0,"profile \'");
      uVar3 = (decltype(uVar3))png_safecat(auStack_d0,lVar1 + 0x4f,lVar1,param_3);
      uVar3 = (decltype(uVar3))png_safecat(auStack_d0,0xc4,uVar3,&DAT_00a65568);
      uVar2 = (decltype(uVar2))png_format_number(auStack_e8,auStack_d0,3,param_4);
      uVar3 = (decltype(uVar3))png_safecat(auStack_d0,0xc4,uVar3,uVar2);
      uVar3 = (decltype(uVar3))png_safecat(auStack_d0,0xc4,uVar3,&DAT_00a65570);
      png_safecat(auStack_d0,0xc4,uVar3,"too short");
      uVar2 = 2;
    }
    uVar3 = 0;
    png_chunk_report(param_1,auStack_d0,uVar2);
  }
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar3;
}

static lift_fn_register lift_reg_lift_c_png_icc_check_length_851f04(0x851f04UL, (void *)static_cast<unsigned long (*)(undefined8, long, undefined8, uint)>(&lift_c_png_icc_check_length));
