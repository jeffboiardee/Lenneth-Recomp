#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_14x7 @ 0x9b1cd8

void jpeg_idct_14x7(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  long lVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  short *psVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  long *plVar21;
  long *plVar22;
  long lVar23;
  long lVar24;
  long lVar25;
  long lVar26;
  int *piVar27;
  int *piVar28;
  long lVar29;
  int local_e0 [8];
  int local_c0 [8];
  int local_a0 [8];
  int local_80 [8];
  int local_60 [8];
  int local_40 [8];
  int local_20 [8];
  
  lVar26 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar11 = (short *)(param_3);
  piVar27 = (int *)(local_e0);
  piVar28 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar11 + 1);
    iVar5 = (int)(intptr_t)psVar11[0x30] * piVar28[0x30];
    lVar25 = (long)((int)(intptr_t)psVar11[0x20] * piVar28[0x20]);
    iVar6 = (int)(intptr_t)psVar11[0x10] * piVar28[0x10];
    lVar15 = (long)((int)(intptr_t)psVar11[8] * piVar28[8]);
    lVar8 = (long)((int)(intptr_t)psVar11[0x18] * piVar28[0x18]);
    iVar7 = (int)(intptr_t)psVar11[0x28] * piVar28[0x28];
    lVar17 = (-(ulong)((uint)((int)*psVar11 * *piVar28) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar11 * *piVar28) << 0xd) + 0x400;
    lVar2 = (long)iVar6 + (long)iVar5;
    lVar16 = lVar17 + lVar2 * 0x28c6;
    lVar14 = (lVar25 - iVar5) * 0x1c37;
    lVar20 = (iVar6 - lVar25) * 0xa12;
    lVar9 = (lVar15 + iVar7) * 0x13a3;
    lVar13 = (lVar15 + lVar8) * 0x1def;
    lVar18 = (lVar8 + iVar7) * -0x2c1f;
    lVar19 = lVar16 + (long)iVar5 * -0x27d + lVar14;
    lVar12 = lVar13 + (lVar15 - lVar8) * -0x573 + lVar9;
    lVar10 = lVar14 + lVar20 + lVar17 + (long)((int)(intptr_t)psVar11[0x20] * piVar28[0x20]) * -0x3aeb;
    lVar14 = lVar13 + (lVar15 - lVar8) * 0x573 + lVar18;
    lVar18 = lVar9 + (long)iVar7 * 0x3bde + lVar18;
    lVar20 = lVar16 + (long)iVar6 * -0x4f0f + lVar20;
    *piVar27 = (int)(lVar19 + lVar12 >> 0xb);
    piVar27[8] = (int)(lVar10 + lVar14 >> 0xb);
    piVar27[0x30] = (int)(lVar19 - lVar12 >> 0xb);
    piVar27[0x28] = (int)(lVar10 - lVar14 >> 0xb);
    piVar27[0x10] = (int)(lVar20 + lVar18 >> 0xb);
    piVar27[0x20] = (int)(lVar20 - lVar18 >> 0xb);
    piVar27[0x18] = (int)(lVar17 + (lVar25 - lVar2) * 0x2d41 >> 0xb);
    psVar11 = (short *)(psVar1);
    piVar27 = (int *)(piVar27 + 1);
    piVar28 = (int *)(piVar28 + 1);
  } while (psVar1 != param_3 + 8);
  plVar21 = (long *)(param_4);
  piVar27 = (int *)(local_e0);
  do {
    iVar5 = piVar27[1];
    plVar22 = (long *)(plVar21 + 1);
    iVar6 = piVar27[3];
    lVar8 = (long)iVar5;
    lVar16 = (long)piVar27[5];
    lVar15 = (long)iVar6;
    iVar7 = piVar27[4];
    iVar3 = piVar27[6];
    iVar4 = piVar27[2];
    lVar14 = (lVar8 + lVar15) * 0x2ab7;
    lVar23 = (long)piVar27[7];
    lVar20 = (lVar8 + lVar16) * 0x2652;
    lVar10 = ((long)iVar3 + (long)iVar4) * 0x2362;
    lVar24 = lVar23 * 0x2000;
    lVar29 = lVar10 + (long)iVar4 * 0x8bd;
    lVar9 = ((long)*piVar27 + 0x4010) * 0x2000;
    lVar12 = lVar14 + lVar20 + lVar24 + (long)iVar5 * -0x2410;
    lVar17 = lVar9 + (long)iVar7 * 0x28c6;
    lVar2 = *plVar21 + (ulong)param_5;
    lVar19 = lVar17 + lVar29;
    lVar13 = (lVar15 + lVar16) * -0x511 + lVar23 * -0x2000;
    lVar10 = lVar10 + (long)iVar3 * -0x3704;
    *(undefined1 *)(*plVar21 + (ulong)param_5) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar19 + lVar12) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar2 + 0xd) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar19 - lVar12) >> 0x12 & 0x3ff));
    lVar19 = lVar9 + (long)iVar7 * 0xa12;
    lVar12 = lVar19 + lVar10;
    lVar14 = lVar13 + (long)iVar6 * -0xd92 + lVar14;
    lVar25 = (long)iVar3 * -0x2c1f + (long)iVar4 * 0x13a3;
    iVar3 = piVar27[5];
    lVar18 = lVar24 + ((lVar8 - lVar15) - lVar16) * 0x2000;
    lVar19 = lVar19 - lVar10;
    lVar10 = lVar9 + (long)iVar7 * -0x1c37;
    *(undefined1 *)(lVar2 + 1) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar12 + lVar14) >> 0x12 & 0x3ff));
    lVar20 = lVar13 + (long)iVar3 * -0x4bf7 + lVar20;
    lVar13 = lVar10 + lVar25;
    lVar17 = lVar17 - lVar29;
    *(undefined1 *)(lVar2 + 0xc) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar12 - lVar14) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar2 + 2) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar13 + lVar20) >> 0x12 & 0x3ff));
    lVar9 = lVar9 + ((long)iVar7 * 0x28c6 + (long)iVar7 * 0xa12 + (long)iVar7 * -0x1c37) * -2;
    lVar14 = (lVar16 - lVar15) * 0x2cf8;
    *(undefined1 *)(lVar2 + 0xb) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar13 - lVar20) >> 0x12 & 0x3ff));
    lVar20 = (lVar8 + lVar16) * 0x1814;
    iVar7 = piVar27[5];
    *(undefined1 *)(lVar2 + 3) = *(undefined1 *)(lVar26 + ((ulong)(lVar9 + lVar18) >> 0x12 & 0x3ff))
    ;
    lVar12 = lVar14 + lVar24 + (long)iVar7 * -0x361a + lVar20;
    lVar10 = lVar10 - lVar25;
    *(undefined1 *)(lVar2 + 10) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar9 - lVar18) >> 0x12 & 0x3ff));
    lVar18 = (lVar8 - lVar15) * 0xef2 + lVar23 * -0x2000;
    *(undefined1 *)(lVar2 + 4) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar10 + lVar12) >> 0x12 & 0x3ff));
    lVar14 = lVar14 + (long)iVar6 * 0x1599 + lVar18;
    *(undefined1 *)(lVar2 + 9) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar10 - lVar12) >> 0x12 & 0x3ff));
    lVar18 = lVar20 + (long)iVar5 * -0x21f5 + lVar18;
    *(undefined1 *)(lVar2 + 5) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar19 + lVar14) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar2 + 8) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar19 - lVar14) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar2 + 6) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar17 + lVar18) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar2 + 7) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar17 - lVar18) >> 0x12 & 0x3ff));
    plVar21 = (long *)(plVar22);
    piVar27 = (int *)(piVar27 + 8);
  } while (plVar22 != param_4 + 7);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_14x7(0x8b1cd8UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_14x7));
