#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_shl(...);
// jpeg_idct_10x10 @ 0x9af1c0

void jpeg_idct_10x10(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  long lVar2;
  int *piVar3;
  long lVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  short *psVar11;
  int iVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  int *piVar19;
  undefined1 *puVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  undefined1 uStack0000000000000000;
  int local_140;
  undefined1 local_13c [28];
  undefined4 local_120 [8];
  int local_100 [8];
  undefined4 local_e0 [8];
  undefined4 local_c0 [8];
  undefined4 local_a0 [8];
  undefined4 local_80 [8];
  int local_60 [8];
  undefined4 local_40 [8];
  undefined4 local_20 [8];
  
  lVar23 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar11 = (short *)(param_3);
  puVar20 = (undefined1 *)(local_13c);
  piVar19 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar11 + 1);
    lVar10 = (long)((int)(intptr_t)psVar11[0x18] * piVar19[0x18]) + (long)((int)(intptr_t)psVar11[0x38] * piVar19[0x38])
    ;
    lVar13 = (long)((int)(intptr_t)psVar11[0x18] * piVar19[0x18]) - (long)((int)(intptr_t)psVar11[0x38] * piVar19[0x38])
    ;
    iVar6 = (int)(intptr_t)psVar11[8] * piVar19[8];
    iVar12 = (int)(intptr_t)psVar11[0x20] * piVar19[0x20];
    lVar22 = (long)((int)(intptr_t)psVar11[0x28] * piVar19[0x28]) * 0x2000;
    lVar14 = ((long)((int)(intptr_t)psVar11[0x30] * piVar19[0x30]) +
             (long)((int)(intptr_t)psVar11[0x10] * piVar19[0x10])) * 0x1a9a;
    lVar16 = lVar14 + (long)((int)(intptr_t)psVar11[0x10] * piVar19[0x10]) * 0x1071;
    lVar14 = lVar14 + (long)((int)(intptr_t)psVar11[0x30] * piVar19[0x30]) * -0x45a4;
    lVar18 = lVar22 + lVar13 * -0x19e3;
    lVar2 = (-(ulong)((uint)((int)*psVar11 * *piVar19) >> 0x1f) & 0xffffe00000000000 |
            (ulong)(uint)((int)*psVar11 * *piVar19) << 0xd) + 0x400;
    lVar9 = lVar2 + (long)iVar12 * 0x249d;
    lVar22 = lVar22 + lVar13 * 0x9e3;
    lVar7 = lVar2 + (long)iVar12 * -0xdfc;
    lVar15 = lVar10 * 0x1e6f + (long)iVar6 * 0x2cb3 + lVar22;
    lVar17 = lVar18 + lVar10 * -0x12cf + (long)iVar6 * 0x148c;
    lVar8 = lVar9 + lVar16;
    lVar4 = lVar7 + lVar14;
    lVar18 = ((long)iVar6 * 0x2853 + lVar10 * -0x12cf) - lVar18;
    lVar9 = lVar9 - lVar16;
    lVar7 = lVar7 - lVar14;
    lVar22 = (long)iVar6 * 0x714 + lVar10 * -0x1e6f + lVar22;
    iVar6 = (iVar6 - (int)lVar13) - (int)(intptr_t)psVar11[0x28] * piVar19[0x28];
    *(int *)(puVar20 + -4) = (int)(lVar8 + lVar15 >> 0xb);
    iVar12 = (int)(lVar2 + ((long)iVar12 * 0x249d + (long)iVar12 * -0xdfc) * -2 >> 0xb);
    *(int *)(puVar20 + 0x1c) = (int)(lVar4 + lVar18 >> 0xb);
    *(int *)(puVar20 + 0x11c) = (int)(lVar8 - lVar15 >> 0xb);
    *(int *)(puVar20 + 0xfc) = (int)(lVar4 - lVar18 >> 0xb);
    *(int *)(puVar20 + 0x3c) = iVar6 * 4 + iVar12;
    *(int *)(puVar20 + 0xdc) = iVar12 + iVar6 * -4;
    *(int *)(puVar20 + 0x5c) = (int)(lVar7 + lVar17 >> 0xb);
    *(int *)(puVar20 + 0xbc) = (int)(lVar7 - lVar17 >> 0xb);
    *(int *)(puVar20 + 0x7c) = (int)(lVar9 + lVar22 >> 0xb);
    *(int *)(puVar20 + 0x9c) = (int)(lVar9 - lVar22 >> 0xb);
    psVar11 = (short *)(psVar1);
    puVar20 = (undefined1 *)(puVar20 + 4);
    piVar19 = (int *)(piVar19 + 1);
  } while (psVar1 != param_3 + 8);
  piVar19 = (int *)(&local_140);
  do {
    piVar3 = (int *)(piVar19 + 8);
    iVar6 = piVar19[1];
    lVar2 = (long)piVar19[3] + (long)piVar19[7];
    lVar7 = ((long)*piVar19 + 0x4010) * 0x2000;
    iVar12 = piVar19[4];
    lVar21 = (long)piVar19[3] - (long)piVar19[7];
    iVar5 = piVar19[5];
    lVar14 = (long)iVar5 * 0x2000;
    lVar17 = ((long)piVar19[6] + (long)piVar19[2]) * 0x1a9a;
    lVar16 = lVar17 + (long)piVar19[2] * 0x1071;
    lVar24 = (decltype(lVar24))NEON_shl(lVar2 * 0x141,4);
    lVar10 = lVar7 + (long)iVar12 * 0x249d;
    lVar22 = lVar14 + lVar21 * 0x9e3;
    lVar9 = lVar10 + lVar16;
    lVar15 = lVar2 * 0x1e6f + (long)iVar6 * 0x2cb3 + lVar22;
    lVar17 = lVar17 + (long)piVar19[6] * -0x45a4;
    lVar8 = *param_4;
    lVar24 = lVar24 + lVar2 * -0x141;
    lVar14 = lVar14 + lVar21 * -0x19e3;
    lVar13 = lVar7 + (long)iVar12 * -0xdfc;
    *(undefined1 *)(lVar8 + (ulong)param_5) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar9 + lVar15) >> 0x12 & 0x3ff));
    lVar18 = ((long)iVar6 * 0x2853 - lVar24) - lVar14;
    lVar8 = lVar8 + (ulong)param_5;
    lVar4 = lVar13 + lVar17;
    *(undefined1 *)(lVar8 + 9) = *(undefined1 *)(lVar23 + ((ulong)(lVar9 - lVar15) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar8 + 1) = *(undefined1 *)(lVar23 + ((ulong)(lVar4 + lVar18) >> 0x12 & 0x3ff))
    ;
    lVar15 = (iVar6 - lVar21) * 0x2000 + (long)iVar5 * -0x2000;
    lVar7 = lVar7 + ((long)iVar12 * 0x249d + (long)iVar12 * -0xdfc) * -2;
    *(undefined1 *)(lVar8 + 8) = *(undefined1 *)(lVar23 + ((ulong)(lVar4 - lVar18) >> 0x12 & 0x3ff))
    ;
    lVar10 = lVar10 - lVar16;
    *(undefined1 *)(lVar8 + 2) = *(undefined1 *)(lVar23 + ((ulong)(lVar7 + lVar15) >> 0x12 & 0x3ff))
    ;
    lVar13 = lVar13 - lVar17;
    lVar9 = (lVar14 - lVar24) + (long)iVar6 * 0x148c;
    *(undefined1 *)(lVar8 + 7) = *(undefined1 *)(lVar23 + ((ulong)(lVar7 - lVar15) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar8 + 3) = *(undefined1 *)(lVar23 + ((ulong)(lVar13 + lVar9) >> 0x12 & 0x3ff))
    ;
    lVar22 = (long)iVar6 * 0x714 + lVar2 * -0x1e6f + lVar22;
    *(undefined1 *)(lVar8 + 6) = *(undefined1 *)(lVar23 + ((ulong)(lVar13 - lVar9) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar8 + 4) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar10 + lVar22) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar8 + 5) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar10 - lVar22) >> 0x12 & 0x3ff));
    param_4 = param_4 + 1;
    piVar19 = (int *)(piVar3);
  } while (piVar3 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_10x10(0x8af1c0UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_10x10));
