#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_14x14 @ 0x9b0570

void jpeg_idct_14x14(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  int *piVar2;
  long lVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  short *psVar14;
  int iVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  long lVar25;
  long lVar26;
  long lVar27;
  undefined1 *puVar28;
  long lVar29;
  long lVar30;
  long lVar31;
  long lVar32;
  int *piVar33;
  undefined1 uStack0000000000000000;
  int local_1c0;
  undefined1 local_1bc [28];
  undefined4 local_1a0 [8];
  undefined4 local_180 [8];
  int local_160 [8];
  undefined4 local_140 [8];
  undefined4 local_120 [8];
  undefined4 local_100 [8];
  undefined4 local_e0 [8];
  undefined4 local_c0 [8];
  undefined4 local_a0 [8];
  int local_80 [8];
  undefined4 local_60 [8];
  undefined4 local_40 [8];
  undefined4 local_20 [8];
  
  lVar29 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar14 = (short *)(param_3);
  puVar28 = (undefined1 *)(local_1bc);
  piVar33 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar14 + 1);
    iVar5 = (int)(intptr_t)psVar14[0x18] * piVar33[0x18];
    iVar6 = (int)(intptr_t)psVar14[8] * piVar33[8];
    iVar7 = (int)(intptr_t)psVar14[0x28] * piVar33[0x28];
    lVar11 = (long)iVar5;
    lVar20 = (long)iVar6;
    lVar27 = (long)iVar7;
    sVar4 = psVar14[0x38];
    iVar8 = (int)(intptr_t)psVar14[0x20] * piVar33[0x20];
    lVar30 = (lVar20 + lVar11) * 0x2ab7;
    iVar15 = piVar33[0x38];
    lVar32 = (lVar20 + lVar27) * 0x2652;
    iVar9 = (int)(intptr_t)psVar14[0x10] * piVar33[0x10];
    lVar16 = (long)(sVar4 * iVar15);
    iVar10 = (int)(intptr_t)psVar14[0x30] * piVar33[0x30];
    lVar24 = (lVar27 - lVar11) * 0x2cf8;
    lVar25 = (lVar20 + lVar27) * 0x1814;
    lVar19 = ((long)iVar10 + (long)iVar9) * 0x2362;
    lVar23 = lVar19 + (long)iVar10 * -0x3704;
    lVar19 = lVar19 + (long)iVar9 * 0x8bd;
    lVar18 = (-(ulong)((uint)((int)*psVar14 * *piVar33) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar14 * *piVar33) << 0xd) + 0x400;
    lVar22 = (long)iVar10 * -0x2c1f + (long)iVar9 * 0x13a3;
    lVar12 = (lVar11 + lVar27) * -0x511 + lVar16 * -0x2000;
    lVar27 = lVar18 + (long)iVar8 * 0x28c6;
    lVar21 = lVar18 + (long)iVar8 * 0xa12;
    lVar13 = lVar18 + (long)iVar8 * -0x1c37;
    lVar17 = lVar21 + lVar23;
    lVar3 = lVar24 + lVar16 * 0x2000 + (long)iVar7 * -0x361a + lVar25;
    lVar26 = lVar30 + lVar32 + lVar16 * 0x2000 + (long)iVar6 * -0x2410;
    lVar21 = lVar21 - lVar23;
    lVar23 = lVar27 + lVar19;
    lVar31 = lVar13 + lVar22;
    lVar16 = (lVar20 - lVar11) * 0xef2 + lVar16 * -0x2000;
    lVar13 = lVar13 - lVar22;
    lVar30 = lVar12 + (long)iVar5 * -0xd92 + lVar30;
    lVar32 = lVar12 + (long)iVar7 * -0x4bf7 + lVar32;
    lVar12 = lVar25 + (long)iVar6 * -0x21f5 + lVar16;
    lVar16 = lVar24 + (long)iVar5 * 0x1599 + lVar16;
    lVar27 = lVar27 - lVar19;
    *(int *)(puVar28 + 0x7c) = (int)(lVar13 + lVar3 >> 0xb);
    iVar7 = ((int)(lVar20 - lVar11) + sVar4 * iVar15) - iVar7;
    *(int *)(puVar28 + 0x9c) = (int)(lVar21 + lVar16 >> 0xb);
    *(int *)(puVar28 + 0xbc) = (int)(lVar27 + lVar12 >> 0xb);
    iVar15 = (int)(lVar18 + ((long)iVar8 * 0x28c6 + (long)iVar8 * 0xa12 + (long)iVar8 * -0x1c37) *
                            -2 >> 0xb);
    *(int *)(puVar28 + 0x1c) = (int)(lVar17 + lVar30 >> 0xb);
    *(int *)(puVar28 + 0x5c) = iVar7 * 4 + iVar15;
    *(int *)(puVar28 + -4) = (int)(lVar23 + lVar26 >> 0xb);
    *(int *)(puVar28 + 0x19c) = (int)(lVar23 - lVar26 >> 0xb);
    *(int *)(puVar28 + 0x17c) = (int)(lVar17 - lVar30 >> 0xb);
    *(int *)(puVar28 + 0x3c) = (int)(lVar31 + lVar32 >> 0xb);
    *(int *)(puVar28 + 0x15c) = (int)(lVar31 - lVar32 >> 0xb);
    *(int *)(puVar28 + 0x13c) = iVar15 + iVar7 * -4;
    *(int *)(puVar28 + 0x11c) = (int)(lVar13 - lVar3 >> 0xb);
    *(int *)(puVar28 + 0xfc) = (int)(lVar21 - lVar16 >> 0xb);
    *(int *)(puVar28 + 0xdc) = (int)(lVar27 - lVar12 >> 0xb);
    psVar14 = (short *)(psVar1);
    puVar28 = (undefined1 *)(puVar28 + 4);
    piVar33 = (int *)(piVar33 + 1);
  } while (psVar1 != param_3 + 8);
  piVar33 = (int *)(&local_1c0);
  do {
    iVar15 = piVar33[1];
    piVar2 = (int *)(piVar33 + 8);
    lVar11 = (long)piVar33[3];
    lVar32 = (long)iVar15;
    iVar5 = piVar33[5];
    iVar6 = piVar33[4];
    lVar19 = (long)iVar5;
    iVar7 = piVar33[6];
    iVar8 = piVar33[2];
    lVar17 = (lVar32 + lVar11) * 0x2ab7;
    lVar20 = (long)piVar33[7];
    lVar31 = (lVar32 + lVar19) * 0x2652;
    lVar12 = ((long)iVar7 + (long)iVar8) * 0x2362;
    lVar22 = lVar20 * 0x2000;
    lVar13 = lVar12 + (long)iVar8 * 0x8bd;
    lVar16 = ((long)*piVar33 + 0x4010) * 0x2000;
    lVar23 = lVar17 + lVar31 + lVar22 + (long)iVar15 * -0x2410;
    lVar18 = lVar16 + (long)iVar6 * 0x28c6;
    lVar27 = *param_4 + (ulong)param_5;
    lVar21 = lVar18 + lVar13;
    lVar12 = lVar12 + (long)iVar7 * -0x3704;
    iVar9 = piVar33[3];
    lVar30 = (lVar11 + lVar19) * -0x511 + lVar20 * -0x2000;
    *(undefined1 *)(*param_4 + (ulong)param_5) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar21 + lVar23) >> 0x12 & 0x3ff));
    lVar17 = lVar30 + (long)iVar9 * -0xd92 + lVar17;
    lVar3 = lVar22 + ((lVar32 - lVar11) - lVar19) * 0x2000;
    *(undefined1 *)(lVar27 + 0xd) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar21 - lVar23) >> 0x12 & 0x3ff));
    lVar21 = lVar16 + (long)iVar6 * 0xa12;
    lVar23 = lVar21 + lVar12;
    lVar24 = (long)iVar7 * -0x2c1f + (long)iVar8 * 0x13a3;
    lVar21 = lVar21 - lVar12;
    lVar18 = lVar18 - lVar13;
    lVar12 = lVar16 + (long)iVar6 * -0x1c37;
    *(undefined1 *)(lVar27 + 1) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar23 + lVar17) >> 0x12 & 0x3ff));
    lVar31 = lVar30 + (long)iVar5 * -0x4bf7 + lVar31;
    lVar30 = lVar12 + lVar24;
    *(undefined1 *)(lVar27 + 0xc) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar23 - lVar17) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar27 + 2) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar30 + lVar31) >> 0x12 & 0x3ff));
    lVar16 = lVar16 + ((long)iVar6 * 0x28c6 + (long)iVar6 * 0xa12 + (long)iVar6 * -0x1c37) * -2;
    lVar13 = (lVar19 - lVar11) * 0x2cf8;
    *(undefined1 *)(lVar27 + 0xb) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar30 - lVar31) >> 0x12 & 0x3ff));
    lVar31 = (lVar32 + lVar19) * 0x1814;
    *(undefined1 *)(lVar27 + 3) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar16 + lVar3) >> 0x12 & 0x3ff));
    lVar12 = lVar12 - lVar24;
    lVar17 = lVar13 + lVar22 + (long)iVar5 * -0x361a + lVar31;
    *(undefined1 *)(lVar27 + 10) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar16 - lVar3) >> 0x12 & 0x3ff));
    iVar5 = piVar33[3];
    lVar23 = (lVar32 - lVar11) * 0xef2 + lVar20 * -0x2000;
    *(undefined1 *)(lVar27 + 4) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar12 + lVar17) >> 0x12 & 0x3ff));
    lVar3 = lVar13 + (long)iVar5 * 0x1599 + lVar23;
    *(undefined1 *)(lVar27 + 9) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar12 - lVar17) >> 0x12 & 0x3ff));
    lVar23 = lVar31 + (long)iVar15 * -0x21f5 + lVar23;
    *(undefined1 *)(lVar27 + 5) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar21 + lVar3) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar27 + 8) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar21 - lVar3) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar27 + 6) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar18 + lVar23) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar27 + 7) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar18 - lVar23) >> 0x12 & 0x3ff));
    param_4 = param_4 + 1;
    piVar33 = (int *)(piVar2);
  } while (piVar2 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_14x14(0x8b0570UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_14x14));
