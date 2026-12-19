#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_5x5 @ 0x9ae0e0

void jpeg_idct_5x5(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  long lVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  long *plVar6;
  long *plVar7;
  int *piVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  int local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  piVar8 = (int *)(*(int **)(param_2 + 0x58));
  lVar18 = (long)((int)param_3[0x10] * piVar8[0x10]) - (long)((int)param_3[0x20] * piVar8[0x20]);
  lVar5 = (long)((int)param_3[0x10] * piVar8[0x10]) + (long)((int)param_3[0x20] * piVar8[0x20]);
  lVar17 = (long)((int)param_3[0x11] * piVar8[0x11]) - (long)((int)param_3[0x21] * piVar8[0x21]);
  lVar3 = (long)((int)param_3[0x11] * piVar8[0x11]) + (long)((int)param_3[0x21] * piVar8[0x21]);
  lVar1 = (-(ulong)((uint)((int)*param_3 * *piVar8) >> 0x1f) & 0xffffe00000000000 |
          (ulong)(uint)((int)*param_3 * *piVar8) << 0xd) + 0x400;
  lVar13 = ((long)((int)param_3[0x18] * piVar8[0x18]) + (long)((int)param_3[8] * piVar8[8])) *
           0x1a9a;
  lVar10 = lVar1 + lVar18 * 0xb50;
  lVar2 = (-(ulong)((uint)((int)param_3[1] * piVar8[1]) >> 0x1f) & 0xffffe00000000000 |
          (ulong)(uint)((int)param_3[1] * piVar8[1]) << 0xd) + 0x400;
  lVar15 = lVar13 + (long)((int)param_3[8] * piVar8[8]) * 0x1071;
  lVar13 = lVar13 + (long)((int)param_3[0x18] * piVar8[0x18]) * -0x45a4;
  lVar12 = ((long)((int)param_3[0x19] * piVar8[0x19]) + (long)((int)param_3[9] * piVar8[9])) *
           0x1a9a;
  lVar9 = lVar2 + lVar17 * 0xb50;
  lVar11 = lVar10 + lVar5 * 0x194c;
  lVar14 = lVar12 + (long)((int)param_3[9] * piVar8[9]) * 0x1071;
  lVar10 = lVar10 + lVar5 * -0x194c;
  lVar12 = lVar12 + (long)((int)param_3[0x19] * piVar8[0x19]) * -0x45a4;
  lVar5 = lVar9 + lVar3 * 0x194c;
  lVar9 = lVar9 + lVar3 * -0x194c;
  local_68 = (int)(lVar11 + lVar15 >> 0xb);
  local_54 = (int)(lVar10 + lVar13 >> 0xb);
  lVar4 = *(long *)(param_1 + 0x1b8) + -0x180;
  local_40 = (int)(lVar1 + lVar18 * -0x2d40 >> 0xb);
  local_3c = (int)(lVar2 + lVar17 * -0x2d40 >> 0xb);
  local_50 = (int)(lVar9 + lVar12 >> 0xb);
  local_14 = (int)(lVar5 - lVar14 >> 0xb);
  lVar17 = (long)((int)param_3[0x13] * piVar8[0x13]) - (long)((int)param_3[0x23] * piVar8[0x23]);
  lVar3 = (long)((int)param_3[0x13] * piVar8[0x13]) + (long)((int)param_3[0x23] * piVar8[0x23]);
  local_18 = (int)(lVar11 - lVar15 >> 0xb);
  local_28 = (int)(lVar9 - lVar12 >> 0xb);
  local_2c = (int)(lVar10 - lVar13 >> 0xb);
  local_64 = (int)(lVar5 + lVar14 >> 0xb);
  lVar19 = (long)((int)param_3[0x12] * piVar8[0x12]) - (long)((int)param_3[0x22] * piVar8[0x22]);
  lVar5 = (long)((int)param_3[0x12] * piVar8[0x12]) + (long)((int)param_3[0x22] * piVar8[0x22]);
  lVar1 = (-(ulong)((uint)((int)param_3[2] * piVar8[2]) >> 0x1f) & 0xffffe00000000000 |
          (ulong)(uint)((int)param_3[2] * piVar8[2]) << 0xd) + 0x400;
  lVar12 = ((long)((int)param_3[0x1a] * piVar8[0x1a]) + (long)((int)param_3[10] * piVar8[10])) *
           0x1a9a;
  lVar10 = lVar1 + lVar19 * 0xb50;
  lVar2 = (-(ulong)((uint)((int)param_3[3] * piVar8[3]) >> 0x1f) & 0xffffe00000000000 |
          (ulong)(uint)((int)param_3[3] * piVar8[3]) << 0xd) + 0x400;
  lVar16 = lVar12 + (long)((int)param_3[10] * piVar8[10]) * 0x1071;
  lVar12 = lVar12 + (long)((int)param_3[0x1a] * piVar8[0x1a]) * -0x45a4;
  lVar14 = ((long)((int)param_3[0x1b] * piVar8[0x1b]) + (long)((int)param_3[0xb] * piVar8[0xb])) *
           0x1a9a;
  lVar9 = lVar2 + lVar17 * 0xb50;
  lVar11 = lVar10 + lVar5 * 0x194c;
  lVar18 = lVar14 + (long)((int)param_3[0xb] * piVar8[0xb]) * 0x1071;
  lVar10 = lVar10 + lVar5 * -0x194c;
  lVar14 = lVar14 + (long)((int)param_3[0x1b] * piVar8[0x1b]) * -0x45a4;
  lVar5 = lVar9 + lVar3 * 0x194c;
  lVar9 = lVar9 + lVar3 * -0x194c;
  local_10 = (int)(lVar11 - lVar16 >> 0xb);
  local_34 = (int)(lVar2 + lVar17 * -0x2d40 >> 0xb);
  local_4c = (int)(lVar10 + lVar12 >> 0xb);
  local_24 = (int)(lVar10 - lVar12 >> 0xb);
  lVar13 = (long)((int)param_3[0x14] * piVar8[0x14]) - (long)((int)param_3[0x24] * piVar8[0x24]);
  lVar3 = (long)((int)param_3[0x14] * piVar8[0x14]) + (long)((int)param_3[0x24] * piVar8[0x24]);
  lVar2 = (-(ulong)((uint)((int)param_3[4] * piVar8[4]) >> 0x1f) & 0xffffe00000000000 |
          (ulong)(uint)((int)param_3[4] * piVar8[4]) << 0xd) + 0x400;
  lVar12 = ((long)((int)param_3[0x1c] * piVar8[0x1c]) + (long)((int)param_3[0xc] * piVar8[0xc])) *
           0x1a9a;
  lVar10 = lVar2 + lVar13 * 0xb50;
  lVar15 = lVar12 + (long)((int)param_3[0xc] * piVar8[0xc]) * 0x1071;
  lVar12 = lVar12 + (long)((int)param_3[0x1c] * piVar8[0x1c]) * -0x45a4;
  lVar17 = lVar10 + lVar3 * 0x194c;
  lVar10 = lVar10 + lVar3 * -0x194c;
  local_60 = (int)(lVar11 + lVar16 >> 0xb);
  local_38 = (int)(lVar1 + lVar19 * -0x2d40 >> 0xb);
  local_5c = (int)(lVar5 + lVar18 >> 0xb);
  local_c = (int)(lVar5 - lVar18 >> 0xb);
  local_48 = (int)(lVar9 + lVar14 >> 0xb);
  local_20 = (int)(lVar9 - lVar14 >> 0xb);
  local_58 = (int)(lVar17 + lVar15 >> 0xb);
  local_8 = (int)(lVar17 - lVar15 >> 0xb);
  local_44 = (int)(lVar10 + lVar12 >> 0xb);
  local_1c = (int)(lVar10 - lVar12 >> 0xb);
  local_30 = (int)(lVar2 + lVar13 * -0x2d40 >> 0xb);
  piVar8 = (int *)(&local_68);
  plVar6 = (long *)(param_4);
  do {
    plVar7 = (long *)(plVar6 + 1);
    lVar1 = *plVar6 + (param_5 & 0xffffffff);
    lVar10 = (long)piVar8[2] - (long)piVar8[4];
    lVar2 = (long)piVar8[2] + (long)piVar8[4];
    lVar9 = ((long)*piVar8 + 0x4010) * 0x2000;
    lVar11 = ((long)piVar8[3] + (long)piVar8[1]) * 0x1a9a;
    lVar17 = lVar11 + (long)piVar8[1] * 0x1071;
    lVar5 = lVar9 + lVar10 * 0xb50;
    lVar3 = lVar5 + lVar2 * 0x194c;
    lVar5 = lVar5 + lVar2 * -0x194c;
    lVar11 = lVar11 + (long)piVar8[3] * -0x45a4;
    *(undefined1 *)(*plVar6 + (param_5 & 0xffffffff)) =
         *(undefined1 *)(lVar4 + ((ulong)(lVar3 + lVar17) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar1 + 4) = *(undefined1 *)(lVar4 + ((ulong)(lVar3 - lVar17) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar1 + 1) = *(undefined1 *)(lVar4 + ((ulong)(lVar5 + lVar11) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar1 + 3) = *(undefined1 *)(lVar4 + ((ulong)(lVar5 - lVar11) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar1 + 2) =
         *(undefined1 *)(lVar4 + ((ulong)(lVar9 + lVar10 * -0x2d40) >> 0x12 & 0x3ff));
    piVar8 = (int *)(piVar8 + 5);
    plVar6 = (long *)(plVar7);
  } while (plVar7 != param_4 + 5);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_5x5(0x8ae0e0UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_5x5));
