#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row_sub3_neon @ 0x97b03c

void png_read_filter_row_sub3_neon(long param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  uint uVar5;
  ulong uVar6;
  undefined8 uVar7;
  char cVar8;
  char cVar10;
  char cVar11;
  char cVar12;
  undefined8 uVar9;
  char cVar13;
  char cVar15;
  char cVar16;
  char cVar17;
  undefined8 uVar14;
  char cVar18;
  char cVar19;
  char cVar20;
  char cVar21;
  
  lVar2 = *(long *)(param_1 + 8);
  uVar6 = 0;
  uVar3 = *param_2;
  uVar4 = param_2[1];
  puVar1 = (undefined8 *)(param_2);
  while ((void *)puVar1 < (undefined8 *)((long)param_2 + lVar2)) {
    cVar18 = (char)uVar6 + (char)uVar3;
    cVar19 = (char)(uVar6 >> 8) + (char)((ulong)uVar3 >> 8);
    cVar20 = (char)(uVar6 >> 0x10) + (char)((ulong)uVar3 >> 0x10);
    cVar21 = (char)(uVar6 >> 0x18) + (char)((ulong)uVar3 >> 0x18);
    uVar14 = (decltype(uVar14))NEON_ext(uVar3,uVar4,3,1);
    uVar9 = (decltype(uVar9))NEON_ext(uVar3,uVar4,6,1);
    uVar7 = (decltype(uVar7))NEON_ext(uVar4,uVar4,1,1);
    cVar13 = (char)uVar14 + cVar18;
    cVar15 = (char)((ulong)uVar14 >> 8) + cVar19;
    cVar16 = (char)((ulong)uVar14 >> 0x10) + cVar20;
    cVar17 = (char)((ulong)uVar14 >> 0x18) + cVar21;
    uVar4 = *(undefined8 *)((long)puVar1 + 0x14);
    uVar3 = *(undefined8 *)((long)puVar1 + 0xcU);
    cVar8 = (char)uVar9 + cVar13;
    cVar10 = (char)((ulong)uVar9 >> 8) + cVar15;
    cVar11 = (char)((ulong)uVar9 >> 0x10) + cVar16;
    cVar12 = (char)((ulong)uVar9 >> 0x18) + cVar17;
    uVar5 = (decltype(uVar5))CONCAT13((char)((ulong)uVar7 >> 0x18) + cVar12,
                     CONCAT12((char)((ulong)uVar7 >> 0x10) + cVar11,
                              CONCAT11((char)((ulong)uVar7 >> 8) + cVar10,(char)uVar7 + cVar8)));
    uVar6 = (ulong)uVar5;
    *(uint *)puVar1 = CONCAT13(cVar21,CONCAT12(cVar20,CONCAT11(cVar19,cVar18)));
    *(uint *)((long)puVar1 + 3) = CONCAT13(cVar17,CONCAT12(cVar16,CONCAT11(cVar15,cVar13)));
    *(uint *)((long)puVar1 + 6) = CONCAT13(cVar12,CONCAT12(cVar11,CONCAT11(cVar10,cVar8)));
    *(uint *)((long)puVar1 + 9) = uVar5;
    puVar1 = (undefined8 *)((long)puVar1 + 0xcU);
  }
  return;
}


static lift_fn_register lift_reg_png_read_filter_row_sub3_neon(0x87b03cUL, (void *)static_cast<void (*)(long, undefined8 *)>(&png_read_filter_row_sub3_neon));
