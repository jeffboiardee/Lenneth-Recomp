#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_6x12 @ 0x9b3f2c

void jpeg_idct_6x12(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  long lVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  ulong uVar7;
  long lVar8;
  short *psVar9;
  long lVar10;
  long lVar11;
  ulong uVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  int *piVar23;
  long lVar24;
  int *piVar25;
  undefined1 uStack0000000000000000;
  int local_120 [6];
  int local_108 [6];
  int local_f0 [6];
  int local_d8 [6];
  int local_c0 [6];
  int local_a8 [6];
  int local_90 [6];
  int local_78 [6];
  int local_60 [6];
  int local_48 [6];
  int local_30 [6];
  int local_18 [6];
  
  lVar24 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar9 = (short *)(param_3);
  piVar23 = (int *)(local_120);
  piVar25 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar9 + 1);
    iVar3 = (int)(intptr_t)psVar9[8] * piVar25[8];
    iVar4 = (int)(intptr_t)psVar9[0x38] * piVar25[0x38];
    lVar16 = (long)((int)(intptr_t)psVar9[0x28] * piVar25[0x28]);
    iVar5 = (int)(intptr_t)psVar9[0x18] * piVar25[0x18];
    lVar13 = iVar3 + lVar16;
    lVar14 = (long)iVar4;
    lVar10 = iVar3 - lVar14;
    lVar17 = (lVar13 + lVar14) * 0x1b8d;
    uVar6 = (int)(intptr_t)psVar9[0x10] * piVar25[0x10];
    lVar15 = (lVar16 + lVar14) * -0x2175;
    lVar19 = lVar17 + lVar13 * 0x8a0 + lVar13 * -0x45;
    uVar12 = -(ulong)((uint)((int)(intptr_t)psVar9[0x30] * piVar25[0x30]) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)(intptr_t)psVar9[0x30] * piVar25[0x30]) << 0xd;
    uVar7 = -(ulong)(uVar6 >> 0x1f) & 0xffffe00000000000 | (ulong)uVar6 << 0xd;
    lVar20 = (lVar10 + (iVar5 - lVar16)) * 0x1151;
    lVar22 = uVar7 - uVar12;
    lVar18 = lVar19 + (long)iVar5 * 0x29cf + (long)iVar3 * 0x8f7;
    lVar13 = (-(ulong)((uint)((int)*psVar9 * *piVar25) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar9 * *piVar25) << 0xd) + 0x400;
    lVar14 = lVar13 + (long)((int)(intptr_t)psVar9[0x20] * piVar25[0x20]) * 0x2731;
    lVar2 = (long)(int)uVar6 * 0x2bb6 + uVar12;
    lVar11 = lVar20 + lVar10 * 0x187e;
    lVar8 = lVar13 + (long)((int)(intptr_t)psVar9[0x20] * piVar25[0x20]) * -0x2731;
    lVar21 = ((long)(int)uVar6 * 0x2bb6 - uVar7) - uVar12;
    lVar19 = lVar15 + (long)iVar5 * -0x1151 + (long)((int)(intptr_t)psVar9[0x28] * piVar25[0x28]) * -0x2f50 +
             lVar19;
    lVar10 = lVar13 + lVar22;
    lVar15 = lVar17 + (long)iVar5 * -0x29cf + (long)iVar4 * 0x32c6 + lVar15;
    lVar20 = lVar20 + (iVar5 - lVar16) * -0x3b21;
    lVar13 = lVar13 - lVar22;
    lVar16 = lVar14 + lVar2;
    lVar22 = lVar8 + lVar21;
    lVar8 = lVar8 - lVar21;
    lVar14 = lVar14 - lVar2;
    lVar17 = (long)iVar5 * -0x1151 + (long)iVar3 * -0x15a4 + (long)iVar4 * -0x3f74 + lVar17;
    piVar23[0x3c] = (int)(lVar10 - lVar11 >> 0xb);
    piVar23[0xc] = (int)(lVar22 + lVar19 >> 0xb);
    piVar23[0x30] = (int)(lVar8 - lVar15 >> 0xb);
    *piVar23 = (int)(lVar16 + lVar18 >> 0xb);
    piVar23[0x42] = (int)(lVar16 - lVar18 >> 0xb);
    piVar23[6] = (int)(lVar10 + lVar11 >> 0xb);
    piVar23[0x36] = (int)(lVar22 - lVar19 >> 0xb);
    piVar23[0x12] = (int)(lVar8 + lVar15 >> 0xb);
    piVar23[0x18] = (int)(lVar13 + lVar20 >> 0xb);
    piVar23[0x2a] = (int)(lVar13 - lVar20 >> 0xb);
    piVar23[0x1e] = (int)(lVar14 + lVar17 >> 0xb);
    piVar23[0x24] = (int)(lVar14 - lVar17 >> 0xb);
    psVar9 = (short *)(psVar1);
    piVar23 = (int *)(piVar23 + 1);
    piVar25 = (int *)(piVar25 + 1);
  } while (psVar1 != param_3 + 6);
  piVar23 = (int *)(local_120);
  do {
    lVar19 = (long)piVar23[1];
    piVar25 = (int *)(piVar23 + 6);
    lVar22 = (long)piVar23[5];
    iVar3 = piVar23[2];
    lVar17 = (long)piVar23[3];
    lVar15 = ((long)*piVar23 + 0x4010) * 0x2000;
    lVar10 = (lVar19 + lVar22) * 0xbb6;
    lVar13 = lVar15 + (long)piVar23[4] * 0x16a1;
    lVar14 = lVar13 + (long)iVar3 * 0x2731;
    lVar2 = lVar10 + (lVar19 + lVar17) * 0x2000;
    lVar15 = lVar15 + (long)piVar23[4] * -0x2d42;
    lVar16 = (lVar19 - lVar17) - lVar22;
    lVar19 = *param_4 + (ulong)param_5;
    *(undefined1 *)(*param_4 + (ulong)param_5) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar14 + lVar2) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar19 + 5) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar14 - lVar2) >> 0x12 & 0x3ff));
    lVar10 = lVar10 + (lVar22 - lVar17) * 0x2000;
    lVar13 = lVar13 + (long)iVar3 * -0x2731;
    *(undefined1 *)(lVar19 + 1) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar15 + lVar16 * 0x2000) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar19 + 4) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar15 + lVar16 * -0x2000) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar19 + 2) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar13 + lVar10) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar19 + 3) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar13 - lVar10) >> 0x12 & 0x3ff));
    piVar23 = (int *)(piVar25);
    param_4 = param_4 + 1;
  } while (piVar25 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_6x12(0x8b3f2cUL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_6x12));
