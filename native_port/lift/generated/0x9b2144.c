#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_12x6 @ 0x9b2144

void jpeg_idct_12x6(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  short *psVar1;
  long lVar2;
  int iVar3;
  uint uVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  long lVar9;
  long lVar10;
  short *psVar11;
  long lVar12;
  long *plVar13;
  long *plVar14;
  int iVar15;
  long lVar16;
  long lVar17;
  int *piVar18;
  long lVar19;
  int *piVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  long lVar25;
  long lVar26;
  long lVar27;
  long lVar28;
  long lVar29;
  int local_c0 [16];
  int local_80 [8];
  int local_60 [8];
  int local_40 [8];
  int local_20 [8];
  
  lVar26 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar11 = (short *)(param_3);
  piVar18 = (int *)(local_c0);
  piVar20 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar11 + 1);
    sVar5 = psVar11[0x20];
    iVar15 = piVar20[0x20];
    iVar6 = (int)(intptr_t)psVar11[8] * piVar20[8];
    iVar7 = (int)(intptr_t)psVar11[0x28] * piVar20[0x28];
    iVar8 = (int)(intptr_t)psVar11[0x18] * piVar20[0x18];
    lVar22 = (-(ulong)((uint)((int)*psVar11 * *piVar20) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar11 * *piVar20) << 0xd) + 0x400;
    lVar25 = ((long)iVar6 + (long)iVar7) * 0xbb6;
    lVar10 = lVar22 + (long)(sVar5 * iVar15) * 0x16a1;
    lVar2 = lVar25 + ((long)iVar6 + (long)iVar8) * 0x2000;
    lVar9 = lVar10 + (long)((int)(intptr_t)psVar11[0x10] * piVar20[0x10]) * 0x2731;
    iVar6 = (iVar6 - iVar8) - iVar7;
    lVar10 = lVar10 + (long)((int)(intptr_t)psVar11[0x10] * piVar20[0x10]) * -0x2731;
    lVar25 = lVar25 + ((long)iVar7 - (long)iVar8) * 0x2000;
    *piVar18 = (int)(lVar9 + lVar2 >> 0xb);
    iVar15 = (int)(lVar22 + (long)(sVar5 * iVar15) * -0x2d42 >> 0xb);
    piVar18[8] = iVar6 * 4 + iVar15;
    piVar18[0x28] = (int)(lVar9 - lVar2 >> 0xb);
    piVar18[0x20] = iVar15 + iVar6 * -4;
    piVar18[0x10] = (int)(lVar10 + lVar25 >> 0xb);
    piVar18[0x18] = (int)(lVar10 - lVar25 >> 0xb);
    psVar11 = (short *)(psVar1);
    piVar18 = (int *)(piVar18 + 1);
    piVar20 = (int *)(piVar20 + 1);
  } while (psVar1 != param_3 + 8);
  piVar18 = (int *)(local_c0);
  plVar13 = (long *)(param_4);
  do {
    piVar18 = (int *)(piVar18 + 8);
    iVar15 = piVar18[-7];
    iVar6 = piVar18[-3];
    iVar7 = piVar18[-1];
    iVar8 = piVar18[-5];
    lVar29 = (long)iVar6;
    lVar22 = iVar15 + lVar29;
    lVar19 = (long)iVar7;
    iVar3 = piVar18[-4];
    lVar23 = (lVar22 + lVar19) * 0x1b8d;
    uVar4 = piVar18[-6];
    lVar24 = lVar23 + lVar22 * 0x8a0 + lVar22 * -0x45;
    lVar17 = (long)piVar18[-2];
    lVar21 = ((long)piVar18[-8] + 0x4010) * 0x2000;
    lVar28 = lVar24 + (long)iVar8 * 0x29cf + (long)iVar15 * 0x8f7;
    lVar25 = iVar15 - lVar19;
    lVar22 = lVar21 + (long)iVar3 * 0x2731;
    lVar10 = (long)(int)uVar4 * 0x2bb6 + lVar17 * 0x2000;
    lVar2 = lVar22 + lVar10;
    plVar14 = (long *)(plVar13 + 1);
    lVar9 = *plVar13;
    lVar27 = (lVar25 + (iVar8 - lVar29)) * 0x1151;
    lVar12 = (ulong)uVar4 * 0x2000 + lVar17 * -0x2000;
    lVar16 = lVar27 + lVar25 * 0x187e;
    *(undefined1 *)(lVar9 + (param_5 & 0xffffffff)) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar2 + lVar28) >> 0x12 & 0x3ff));
    lVar9 = lVar9 + (param_5 & 0xffffffff);
    lVar25 = lVar21 + lVar12;
    lVar19 = (lVar29 + lVar19) * -0x2175;
    *(undefined1 *)(lVar9 + 0xb) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar2 - lVar28) >> 0x12 & 0x3ff));
    lVar28 = lVar21 + (long)iVar3 * -0x2731;
    lVar17 = (long)(int)uVar4 * 0x2bb6 + (ulong)uVar4 * -0x2000 + lVar17 * -0x2000;
    *(undefined1 *)(lVar9 + 1) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar25 + lVar16) >> 0x12 & 0x3ff));
    lVar2 = lVar28 + lVar17;
    lVar24 = lVar19 + (long)iVar8 * -0x1151 + (long)iVar6 * -0x2f50 + lVar24;
    *(undefined1 *)(lVar9 + 10) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar25 - lVar16) >> 0x12 & 0x3ff));
    lVar28 = lVar28 - lVar17;
    lVar21 = lVar21 - lVar12;
    *(undefined1 *)(lVar9 + 2) = *(undefined1 *)(lVar26 + ((ulong)(lVar2 + lVar24) >> 0x12 & 0x3ff))
    ;
    lVar19 = lVar23 + (long)iVar8 * -0x29cf + (long)iVar7 * 0x32c6 + lVar19;
    *(undefined1 *)(lVar9 + 9) = *(undefined1 *)(lVar26 + ((ulong)(lVar2 - lVar24) >> 0x12 & 0x3ff))
    ;
    lVar27 = lVar27 + (iVar8 - lVar29) * -0x3b21;
    *(undefined1 *)(lVar9 + 3) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar28 + lVar19) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar9 + 8) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar28 - lVar19) >> 0x12 & 0x3ff));
    lVar22 = lVar22 - lVar10;
    *(undefined1 *)(lVar9 + 4) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar21 + lVar27) >> 0x12 & 0x3ff));
    lVar23 = (long)iVar8 * -0x1151 + (long)iVar15 * -0x15a4 + (long)iVar7 * -0x3f74 + lVar23;
    *(undefined1 *)(lVar9 + 7) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar21 - lVar27) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar9 + 5) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar22 + lVar23) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar9 + 6) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar22 - lVar23) >> 0x12 & 0x3ff));
    plVar13 = (long *)(plVar14);
  } while (plVar14 != param_4 + 6);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_12x6(0x8b2144UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_12x6));
