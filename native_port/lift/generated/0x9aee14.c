#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_shl(...);
// jpeg_idct_9x9 @ 0x9aee14

void jpeg_idct_9x9(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  int *piVar2;
  long lVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  short *psVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  undefined1 *puVar19;
  int *piVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  undefined1 uStack0000000000000000;
  int local_120;
  undefined1 local_11c [28];
  undefined4 local_100 [8];
  undefined4 local_e0 [8];
  undefined4 local_c0 [8];
  undefined4 local_a0 [8];
  undefined4 local_80 [8];
  undefined4 local_60 [8];
  undefined4 local_40 [8];
  undefined4 local_20 [8];
  
  lVar21 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar10 = (short *)(param_3);
  puVar19 = (undefined1 *)(local_11c);
  piVar20 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar10 + 1);
    iVar5 = (int)(intptr_t)psVar10[0x10] * piVar20[0x10];
    iVar6 = (int)(intptr_t)psVar10[0x20] * piVar20[0x20];
    lVar8 = (long)((int)(intptr_t)psVar10[0x28] * piVar20[0x28]);
    lVar17 = (long)((int)(intptr_t)psVar10[8] * piVar20[8]);
    lVar7 = (long)((int)(intptr_t)psVar10[0x38] * piVar20[0x38]);
    lVar12 = (lVar17 - lVar8) - lVar7;
    lVar3 = (long)iVar5 + (long)iVar6;
    lVar13 = (long)iVar5 - (long)iVar6;
    lVar23 = (decltype(lVar23))NEON_shl(lVar12 * 0x4f,7);
    lVar15 = (long)((int)(intptr_t)psVar10[0x18] * piVar20[0x18]) * -0x2731;
    lVar16 = (lVar17 + lVar8) * 0x1d17;
    lVar9 = (-(ulong)((uint)((int)*psVar10 * *piVar20) >> 0x1f) & 0xffffe00000000000 |
            (ulong)(uint)((int)*psVar10 * *piVar20) << 0xd) + 0x400;
    lVar11 = (lVar17 + lVar7) * 0xf7a;
    lVar17 = lVar9 + (long)((int)(intptr_t)psVar10[0x30] * piVar20[0x30]) * 0x16a1;
    lVar9 = lVar9 + (long)((int)(intptr_t)psVar10[0x30] * piVar20[0x30]) * -0x2d42;
    lVar14 = lVar15 + (lVar8 - lVar7) * 0x2c91 + lVar11;
    lVar7 = lVar15 + (lVar8 - lVar7) * -0x2c91 + lVar16;
    lVar8 = lVar9 + lVar13 * 0x16a1;
    lVar23 = lVar23 + lVar12 * -0x4f;
    lVar12 = lVar17 + lVar3 * -0x2a87 + (long)iVar5 * 0x22ab;
    lVar15 = lVar17 + lVar3 * 0x2a87 + (long)iVar6 * -0x7dc;
    lVar3 = lVar17 + (long)iVar5 * -0x22ab + (long)iVar6 * 0x7dc;
    lVar17 = lVar16 + lVar11 + (long)((int)(intptr_t)psVar10[0x18] * piVar20[0x18]) * 0x2731;
    *(int *)(puVar19 + 0x3c) = (int)(lVar12 + lVar7 >> 0xb);
    *(int *)(puVar19 + 0xbc) = (int)(lVar12 - lVar7 >> 0xb);
    *(int *)(puVar19 + 0x5c) = (int)(lVar3 + lVar14 >> 0xb);
    *(int *)(puVar19 + -4) = (int)(lVar15 + lVar17 >> 0xb);
    *(int *)(puVar19 + 0xfc) = (int)(lVar15 - lVar17 >> 0xb);
    *(int *)(puVar19 + 0x1c) = (int)(lVar8 + lVar23 >> 0xb);
    *(int *)(puVar19 + 0xdc) = (int)(lVar8 - lVar23 >> 0xb);
    *(int *)(puVar19 + 0x9c) = (int)(lVar3 - lVar14 >> 0xb);
    *(int *)(puVar19 + 0x7c) = (int)(lVar9 + lVar13 * -0x2d42 >> 0xb);
    psVar10 = (short *)(psVar1);
    puVar19 = (undefined1 *)(puVar19 + 4);
    piVar20 = (int *)(piVar20 + 1);
  } while (psVar1 != param_3 + 8);
  piVar20 = (int *)(&local_120);
  do {
    iVar5 = piVar20[2];
    piVar2 = (int *)(piVar20 + 8);
    lVar17 = *param_4;
    iVar6 = piVar20[4];
    lVar14 = (long)piVar20[1];
    lVar18 = (long)piVar20[7];
    lVar12 = (long)piVar20[5];
    iVar4 = piVar20[6];
    lVar9 = (long)iVar5 + (long)iVar6;
    lVar15 = ((long)*piVar20 + 0x4010) * 0x2000;
    lVar8 = (lVar14 + lVar18) * 0xf7a;
    lVar7 = (lVar14 + lVar12) * 0x1d17;
    lVar3 = lVar15 + (long)iVar4 * 0x16a1;
    lVar23 = (long)piVar20[3] * -0x2731;
    lVar22 = lVar3 + lVar9 * 0x2a87 + (long)iVar6 * -0x7dc;
    lVar16 = lVar7 + lVar8 + (long)piVar20[3] * 0x2731;
    lVar11 = (lVar14 - lVar12) - lVar18;
    lVar13 = (long)iVar5 - (long)iVar6;
    *(undefined1 *)(lVar17 + (ulong)param_5) =
         *(undefined1 *)(lVar21 + ((ulong)(lVar22 + lVar16) >> 0x12 & 0x3ff));
    lVar17 = lVar17 + (ulong)param_5;
    lVar15 = lVar15 + (long)iVar4 * -0x2d42;
    lVar14 = lVar15 + lVar13 * 0x16a1;
    *(undefined1 *)(lVar17 + 8) =
         *(undefined1 *)(lVar21 + ((ulong)(lVar22 - lVar16) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar17 + 1) =
         *(undefined1 *)(lVar21 + ((ulong)(lVar14 + lVar11 * 0x2731) >> 0x12 & 0x3ff));
    lVar9 = lVar3 + lVar9 * -0x2a87 + (long)iVar5 * 0x22ab;
    lVar7 = lVar23 + (lVar12 - lVar18) * -0x2c91 + lVar7;
    *(undefined1 *)(lVar17 + 7) =
         *(undefined1 *)(lVar21 + ((ulong)(lVar14 + lVar11 * -0x2731) >> 0x12 & 0x3ff));
    lVar3 = lVar3 + (long)iVar5 * -0x22ab + (long)iVar6 * 0x7dc;
    *(undefined1 *)(lVar17 + 2) = *(undefined1 *)(lVar21 + ((ulong)(lVar9 + lVar7) >> 0x12 & 0x3ff))
    ;
    lVar8 = lVar23 + (lVar12 - lVar18) * 0x2c91 + lVar8;
    *(undefined1 *)(lVar17 + 6) = *(undefined1 *)(lVar21 + ((ulong)(lVar9 - lVar7) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar17 + 3) = *(undefined1 *)(lVar21 + ((ulong)(lVar3 + lVar8) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar17 + 5) = *(undefined1 *)(lVar21 + ((ulong)(lVar3 - lVar8) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar17 + 4) =
         *(undefined1 *)(lVar21 + ((ulong)(lVar15 + lVar13 * -0x2d42) >> 0x12 & 0x3ff));
    param_4 = param_4 + 1;
    piVar20 = (int *)(piVar2);
  } while (piVar2 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_9x9(0x8aee14UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_9x9));
