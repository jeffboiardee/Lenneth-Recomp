#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_shl(...);
// jpeg_idct_7x14 @ 0x9b3ac4

void jpeg_idct_7x14(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  long lVar2;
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
  int *piVar27;
  long lVar28;
  long lVar29;
  int *piVar30;
  long lVar31;
  long lVar32;
  undefined1 uStack0000000000000000;
  int local_188 [7];
  int local_16c [7];
  int local_150 [7];
  int local_134 [7];
  int local_118 [7];
  int local_fc [7];
  int local_e0 [7];
  int local_c4 [7];
  int local_a8 [7];
  int local_8c [7];
  int local_70 [7];
  int local_54 [7];
  int local_38 [7];
  int local_1c [7];
  
  lVar32 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar14 = (short *)(param_3);
  piVar27 = (int *)(local_188);
  piVar30 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar14 + 1);
    iVar5 = (int)(intptr_t)psVar14[0x18] * piVar30[0x18];
    iVar6 = (int)(intptr_t)psVar14[8] * piVar30[8];
    iVar7 = (int)(intptr_t)psVar14[0x28] * piVar30[0x28];
    lVar11 = (long)iVar5;
    lVar18 = (long)iVar6;
    lVar28 = (long)iVar7;
    sVar4 = psVar14[0x38];
    iVar8 = (int)(intptr_t)psVar14[0x20] * piVar30[0x20];
    lVar29 = (lVar18 + lVar11) * 0x2ab7;
    iVar15 = piVar30[0x38];
    lVar31 = (lVar18 + lVar28) * 0x2652;
    iVar9 = (int)(intptr_t)psVar14[0x10] * piVar30[0x10];
    lVar16 = (long)(sVar4 * iVar15);
    iVar10 = (int)(intptr_t)psVar14[0x30] * piVar30[0x30];
    lVar23 = (lVar28 - lVar11) * 0x2cf8;
    lVar25 = (lVar18 + lVar28) * 0x1814;
    lVar17 = ((long)iVar10 + (long)iVar9) * 0x2362;
    lVar22 = lVar17 + (long)iVar10 * -0x3704;
    lVar17 = lVar17 + (long)iVar9 * 0x8bd;
    lVar2 = (-(ulong)((uint)((int)*psVar14 * *piVar30) >> 0x1f) & 0xffffe00000000000 |
            (ulong)(uint)((int)*psVar14 * *piVar30) << 0xd) + 0x400;
    lVar21 = (long)iVar10 * -0x2c1f + (long)iVar9 * 0x13a3;
    lVar12 = (lVar11 + lVar28) * -0x511 + lVar16 * -0x2000;
    lVar28 = lVar2 + (long)iVar8 * 0x28c6;
    lVar19 = lVar2 + (long)iVar8 * 0xa12;
    lVar13 = lVar2 + (long)iVar8 * -0x1c37;
    lVar3 = lVar19 + lVar22;
    lVar20 = lVar23 + lVar16 * 0x2000 + (long)iVar7 * -0x361a + lVar25;
    lVar26 = lVar29 + lVar31 + lVar16 * 0x2000 + (long)iVar6 * -0x2410;
    lVar19 = lVar19 - lVar22;
    lVar22 = lVar28 + lVar17;
    lVar24 = lVar13 + lVar21;
    lVar16 = (lVar18 - lVar11) * 0xef2 + lVar16 * -0x2000;
    lVar13 = lVar13 - lVar21;
    lVar29 = lVar12 + (long)iVar5 * -0xd92 + lVar29;
    lVar31 = lVar12 + (long)iVar7 * -0x4bf7 + lVar31;
    lVar12 = lVar25 + (long)iVar6 * -0x21f5 + lVar16;
    lVar16 = lVar23 + (long)iVar5 * 0x1599 + lVar16;
    lVar28 = lVar28 - lVar17;
    piVar27[0x1c] = (int)(lVar13 + lVar20 >> 0xb);
    iVar7 = ((int)(lVar18 - lVar11) + sVar4 * iVar15) - iVar7;
    piVar27[0x23] = (int)(lVar19 + lVar16 >> 0xb);
    piVar27[0x2a] = (int)(lVar28 + lVar12 >> 0xb);
    iVar15 = (int)(lVar2 + ((long)iVar8 * 0x28c6 + (long)iVar8 * 0xa12 + (long)iVar8 * -0x1c37) * -2
                  >> 0xb);
    piVar27[7] = (int)(lVar3 + lVar29 >> 0xb);
    piVar27[0x15] = iVar7 * 4 + iVar15;
    *piVar27 = (int)(lVar22 + lVar26 >> 0xb);
    piVar27[0x5b] = (int)(lVar22 - lVar26 >> 0xb);
    piVar27[0x54] = (int)(lVar3 - lVar29 >> 0xb);
    piVar27[0xe] = (int)(lVar24 + lVar31 >> 0xb);
    piVar27[0x4d] = (int)(lVar24 - lVar31 >> 0xb);
    piVar27[0x46] = iVar15 + iVar7 * -4;
    piVar27[0x3f] = (int)(lVar13 - lVar20 >> 0xb);
    piVar27[0x38] = (int)(lVar19 - lVar16 >> 0xb);
    piVar27[0x31] = (int)(lVar28 - lVar12 >> 0xb);
    psVar14 = (short *)(psVar1);
    piVar27 = (int *)(piVar27 + 1);
    piVar30 = (int *)(piVar30 + 1);
  } while (psVar1 != param_3 + 7);
  piVar27 = (int *)(local_188);
  do {
    iVar15 = piVar27[2];
    piVar30 = (int *)(piVar27 + 7);
    lVar24 = (long)piVar27[3];
    lVar28 = (long)piVar27[1];
    iVar5 = piVar27[6];
    iVar6 = piVar27[4];
    lVar31 = (long)iVar6;
    lVar12 = ((long)*piVar27 + 0x4010) * 0x2000;
    lVar2 = (long)iVar15 + (long)iVar5;
    lVar3 = (lVar28 + lVar24) * 0x1def;
    lVar11 = (decltype(lVar11))NEON_shl((lVar28 - lVar24) * 0x2d,5);
    lVar13 = lVar12 + lVar2 * 0x28c6;
    lVar16 = (lVar28 + piVar27[5]) * 0x13a3;
    lVar11 = lVar11 + (lVar28 - lVar24) * -0x2d;
    lVar29 = (lVar31 - iVar5) * 0x1c37;
    lVar28 = lVar13 + (long)iVar5 * -0x27d + lVar29;
    lVar19 = (lVar3 - lVar11) + lVar16;
    lVar22 = (iVar15 - lVar31) * 0xa12;
    lVar20 = *param_4;
    lVar24 = (lVar24 + piVar27[5]) * -0x2c1f;
    *(undefined1 *)(lVar20 + (ulong)param_5) =
         *(undefined1 *)(lVar32 + ((ulong)(lVar28 + lVar19) >> 0x12 & 0x3ff));
    lVar29 = lVar29 + lVar22 + lVar12 + (long)iVar6 * -0x3aeb;
    lVar3 = lVar3 + lVar11 + lVar24;
    lVar20 = lVar20 + (ulong)param_5;
    iVar5 = piVar27[5];
    *(undefined1 *)(lVar20 + 6) =
         *(undefined1 *)(lVar32 + ((ulong)(lVar28 - lVar19) >> 0x12 & 0x3ff));
    lVar22 = lVar13 + (long)iVar15 * -0x4f0f + lVar22;
    *(undefined1 *)(lVar20 + 1) =
         *(undefined1 *)(lVar32 + ((ulong)(lVar29 + lVar3) >> 0x12 & 0x3ff));
    lVar24 = lVar16 + (long)iVar5 * 0x3bde + lVar24;
    *(undefined1 *)(lVar20 + 5) =
         *(undefined1 *)(lVar32 + ((ulong)(lVar29 - lVar3) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 2) =
         *(undefined1 *)(lVar32 + ((ulong)(lVar22 + lVar24) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 4) =
         *(undefined1 *)(lVar32 + ((ulong)(lVar22 - lVar24) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 3) =
         *(undefined1 *)(lVar32 + ((ulong)(lVar12 + (lVar31 - lVar2) * 0x2d41) >> 0x12 & 0x3ff));
    param_4 = param_4 + 1;
    piVar27 = (int *)(piVar30);
  } while (piVar30 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_7x14(0x8b3ac4UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_7x14));
