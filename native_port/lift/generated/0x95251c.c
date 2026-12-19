#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" unsigned long FUN_009508a8(undefined8 param_1,long param_2,undefined8 param_3,ulong param_4,
                 undefined8 param_5) LIFT_C_LABEL("FUN_009508a8");
// png_icc_check_tag_table @ 0x95251c

undefined8
lift_c_png_icc_check_tag_table
          (undefined8 param_1,undefined8 param_2,undefined8 param_3,uint param_4,long param_5) LIFT_C_LABEL("png_icc_check_tag_table");
undefined8
lift_c_png_icc_check_tag_table
          (undefined8 param_1,undefined8 param_2,undefined8 param_3,uint param_4,long param_5)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined8 uVar9;
  byte *pbVar10;
  
  iVar2 = (uint)*(byte *)(param_5 + 0x81) * 0x10000 + (uint)*(byte *)(param_5 + 0x80) * 0x1000000 +
          (uint)*(byte *)(param_5 + 0x83) + (uint)*(byte *)(param_5 + 0x82) * 0x100;
  if (iVar2 != 0) {
    pbVar10 = (byte *)(param_5 + 0x84);
    do {
      pbVar1 = (byte *)(pbVar10 + 0xc);
      bVar5 = pbVar10[8];
      bVar6 = pbVar10[9];
      uVar3 = (uint)pbVar10[5] * 0x10000 + (uint)pbVar10[4] * 0x1000000 + (uint)pbVar10[7] +
              (uint)pbVar10[6] * 0x100;
      bVar7 = pbVar10[0xb];
      bVar8 = pbVar10[10];
      iVar4 = (uint)pbVar10[1] * 0x10000 + (uint)*pbVar10 * 0x1000000 + (uint)pbVar10[3] +
              (uint)pbVar10[2] * 0x100;
      if ((uVar3 & 3) != 0) {
        FUN_009508a8((undefined8)(param_1), (long)(0), (undefined8)(param_3), (ulong)(iVar4), (undefined8)("ICC profile tag start not a multiple of 4"));
      }
      if ((param_4 < uVar3) ||
         (param_4 - uVar3 <
          (uint)bVar6 * 0x10000 + (uint)bVar5 * 0x1000000 + (uint)bVar7 + (uint)bVar8 * 0x100)) {
        uVar9 = (decltype(uVar9))FUN_009508a8((undefined8)(param_1), (long)(param_2), (undefined8)(param_3), (ulong)(iVar4), (undefined8)("ICC profile tag outside profile"));
        return uVar9;
      }
      pbVar10 = (byte *)(pbVar1);
    } while (pbVar1 != (byte *)(param_5 + (ulong)(iVar2 - 1) * 0xc + 0x90));
  }
  return 1;
}

static lift_fn_register lift_reg_lift_c_png_icc_check_tag_table_85251c(0x85251cUL, (void *)static_cast<undefined8 (*)(undefined8, undefined8, undefined8, uint, long)>(&lift_c_png_icc_check_tag_table));
