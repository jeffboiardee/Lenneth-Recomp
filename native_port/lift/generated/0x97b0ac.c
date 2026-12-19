#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row_sub4_neon @ 0x97b0ac

void png_read_filter_row_sub4_neon(long param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  char cVar4;
  char cVar9;
  uint uVar5;
  char cVar7;
  char cVar8;
  ulong uVar6;
  char cVar10;
  char cVar12;
  char cVar13;
  undefined4 uVar11;
  char cVar14;
  char cVar15;
  char cVar16;
  char cVar17;
  char cVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  
  puVar2 = (undefined4 *)((long)param_2 + *(long *)(param_1 + 8));
  if (param_2 < (void *)puVar2) {
    uVar6 = 0;
    do {
      uVar11 = *param_2;
      uVar3 = param_2[1];
      uVar19 = param_2[2];
      uVar20 = param_2[3];
      puVar1 = (undefined4 *)(param_2 + 4);
      cVar4 = (char)uVar6 + (char)uVar11;
      cVar7 = (char)(uVar6 >> 8) + (char)((uint)uVar11 >> 8);
      cVar8 = (char)(uVar6 >> 0x10) + (char)((uint)uVar11 >> 0x10);
      cVar9 = (char)(uVar6 >> 0x18) + (char)((uint)uVar11 >> 0x18);
      cVar15 = cVar4 + (char)uVar3;
      cVar16 = cVar7 + (char)((uint)uVar3 >> 8);
      cVar17 = cVar8 + (char)((uint)uVar3 >> 0x10);
      cVar18 = cVar9 + (char)((uint)uVar3 >> 0x18);
      cVar10 = cVar15 + (char)uVar19;
      cVar12 = cVar16 + (char)((uint)uVar19 >> 8);
      cVar13 = cVar17 + (char)((uint)uVar19 >> 0x10);
      cVar14 = cVar18 + (char)((uint)uVar19 >> 0x18);
      uVar5 = (decltype(uVar5))CONCAT13(cVar14 + (char)((uint)uVar20 >> 0x18),
                       CONCAT12(cVar13 + (char)((uint)uVar20 >> 0x10),
                                CONCAT11(cVar12 + (char)((uint)uVar20 >> 8),cVar10 + (char)uVar20)))
      ;
      uVar6 = (ulong)uVar5;
      *param_2 = CONCAT13(cVar9,CONCAT12(cVar8,CONCAT11(cVar7,cVar4)));
      param_2[1] = CONCAT13(cVar18,CONCAT12(cVar17,CONCAT11(cVar16,cVar15)));
      param_2[2] = CONCAT13(cVar14,CONCAT12(cVar13,CONCAT11(cVar12,cVar10)));
      param_2[3] = uVar5;
      param_2 = puVar1;
    } while ((void *)puVar1 < (void *)puVar2);
  }
  return;
}


static lift_fn_register lift_reg_png_read_filter_row_sub4_neon(0x87b0acUL, (void *)static_cast<void (*)(long, undefined4 *)>(&png_read_filter_row_sub4_neon));
