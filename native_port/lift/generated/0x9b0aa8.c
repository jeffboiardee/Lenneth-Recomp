#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_shl(...);
// jpeg_idct_15x15 @ 0x9b0aa8

void jpeg_idct_15x15(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  int *piVar2;
  long lVar3;
  long lVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  long lVar10;
  short *psVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  undefined1 *puVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  int *piVar23;
  long lVar24;
  long lVar25;
  long lVar26;
  long lVar27;
  long lVar28;
  long lVar29;
  long lVar30;
  undefined1 uStack0000000000000000;
  long *local_200;
  int local_1e0;
  undefined1 local_1dc [28];
  undefined4 local_1c0 [8];
  undefined4 local_1a0 [8];
  undefined4 local_180 [8];
  undefined4 local_160 [8];
  undefined4 local_140 [8];
  undefined4 local_120 [8];
  undefined4 local_100 [8];
  undefined4 local_e0 [8];
  undefined4 local_c0 [8];
  undefined4 local_a0 [8];
  undefined4 local_80 [8];
  undefined4 local_60 [8];
  undefined4 local_40 [8];
  undefined4 local_20 [8];
  
  lVar29 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar11 = (short *)(param_3);
  puVar17 = (undefined1 *)(local_1dc);
  piVar23 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar11 + 1);
    iVar5 = (int)(intptr_t)psVar11[8] * piVar23[8];
    iVar6 = (int)(intptr_t)psVar11[0x10] * piVar23[0x10];
    lVar15 = (long)iVar5;
    iVar7 = (int)(intptr_t)psVar11[0x38] * piVar23[0x38];
    iVar8 = (int)(intptr_t)psVar11[0x18] * piVar23[0x18];
    iVar9 = (int)(intptr_t)psVar11[0x30] * piVar23[0x30];
    lVar28 = (long)iVar7;
    lVar10 = (long)((int)(intptr_t)psVar11[0x20] * piVar23[0x20]) + (long)iVar6;
    lVar19 = (long)iVar6 - (long)((int)(intptr_t)psVar11[0x20] * piVar23[0x20]);
    lVar27 = lVar15 - lVar28;
    lVar12 = (long)((int)(intptr_t)psVar11[0x28] * piVar23[0x28]);
    lVar14 = lVar12 * 0x2731 + lVar27 * 0x2d02;
    lVar25 = (lVar15 + lVar28) * 0x1268;
    lVar30 = (decltype(lVar30))NEON_shl(lVar27 * 0x4f,7);
    lVar22 = (-(ulong)((uint)((int)*psVar11 * *piVar23) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar11 * *piVar23) << 0xd) + 0x400;
    lVar13 = lVar22 + (long)iVar9 * -0xdfc;
    lVar26 = lVar22 + (long)iVar9 * 0x249d;
    lVar22 = lVar22 + ((long)iVar9 * 0x249d + (long)iVar9 * -0xdfc) * -2;
    lVar3 = lVar26 + lVar10 * 0x2ace + lVar19 * 0x176;
    lVar4 = lVar13 + lVar10 * -0x2ace + lVar19 * 0x176 + (long)iVar6 * 0x2e13;
    lVar16 = (lVar15 + (iVar8 - lVar28)) * 0x1a9a;
    lVar24 = lVar26 + lVar10 * -0x1182 + lVar19 * -0xcc7;
    lVar20 = lVar16 + (long)iVar5 * 0x1071;
    lVar26 = lVar26 + lVar10 * -0x194c + lVar19 * 0xb50;
    lVar15 = lVar13 + lVar10 * 0x194c + lVar19 * 0xb50;
    lVar16 = lVar16 + (iVar8 - lVar28) * -0x45a4;
    lVar28 = lVar25 + (long)iVar5 * 0xf39 + lVar12 * -0x2731 + (long)iVar8 * -0x1a9a;
    lVar25 = lVar25 + (long)iVar7 * -0x1bd1 + lVar12 * 0x2731 + (long)iVar8 * -0x2b0a;
    lVar18 = lVar22 + lVar19 * 0x16a0;
    lVar21 = lVar14 + (long)iVar5 * -0x2399 + (long)iVar8 * -0x1a9a;
    lVar13 = lVar13 + lVar10 * 0x1182 + lVar19 * -0xcc7 + (long)iVar6 * -0x2e13;
    lVar10 = lVar30 + lVar27 * -0x4f + lVar12 * -0x2731;
    lVar12 = lVar14 + (long)iVar7 * 0x4ea3 + (long)iVar8 * 0x2b0a;
    *(int *)(puVar17 + 0x7c) = (int)(lVar26 + lVar16 >> 0xb);
    *(int *)(puVar17 + 0x9c) = (int)(lVar24 + lVar25 >> 0xb);
    *(int *)(puVar17 + 0x5c) = (int)(lVar4 + lVar28 >> 0xb);
    *(int *)(puVar17 + 0xbc) = (int)(lVar13 + lVar21 >> 0xb);
    *(int *)(puVar17 + -4) = (int)(lVar3 + lVar12 >> 0xb);
    *(int *)(puVar17 + 0x1bc) = (int)(lVar3 - lVar12 >> 0xb);
    *(int *)(puVar17 + 0x1c) = (int)(lVar15 + lVar20 >> 0xb);
    *(int *)(puVar17 + 0x19c) = (int)(lVar15 - lVar20 >> 0xb);
    *(int *)(puVar17 + 0x3c) = (int)(lVar18 + lVar10 >> 0xb);
    *(int *)(puVar17 + 0x17c) = (int)(lVar18 - lVar10 >> 0xb);
    *(int *)(puVar17 + 0x15c) = (int)(lVar4 - lVar28 >> 0xb);
    *(int *)(puVar17 + 0x13c) = (int)(lVar26 - lVar16 >> 0xb);
    *(int *)(puVar17 + 0x11c) = (int)(lVar24 - lVar25 >> 0xb);
    *(int *)(puVar17 + 0xfc) = (int)(lVar13 - lVar21 >> 0xb);
    *(int *)(puVar17 + 0xdc) = (int)(lVar22 + lVar19 * -0x2d40 >> 0xb);
    psVar11 = (short *)(psVar1);
    puVar17 = (undefined1 *)(puVar17 + 4);
    piVar23 = (int *)(piVar23 + 1);
  } while (psVar1 != param_3 + 8);
  piVar23 = (int *)(&local_1e0);
  local_200 = (long *)(param_4);
  do {
    iVar5 = piVar23[1];
    piVar2 = (int *)(piVar23 + 8);
    lVar21 = (long)piVar23[7];
    lVar13 = (long)iVar5;
    iVar6 = piVar23[6];
    lVar28 = (long)piVar23[5];
    lVar19 = lVar28 * 0x2731 + (lVar13 - lVar21) * 0x2d02;
    iVar7 = piVar23[3];
    lVar22 = (long)piVar23[4] + (long)piVar23[2];
    lVar25 = (long)piVar23[2] - (long)piVar23[4];
    lVar18 = ((long)*piVar23 + 0x4010) * 0x2000;
    lVar10 = lVar18 + (long)iVar6 * 0x249d;
    lVar14 = (lVar13 + (iVar7 - lVar21)) * 0x1a9a;
    lVar20 = lVar14 + (long)iVar5 * 0x1071;
    lVar15 = lVar19 + (long)piVar23[7] * 0x4ea3 + (long)iVar7 * 0x2b0a;
    lVar26 = lVar10 + lVar22 * 0x2ace + lVar25 * 0x176;
    lVar16 = lVar18 + (long)iVar6 * -0xdfc;
    lVar3 = *local_200 + (ulong)param_5;
    *(undefined1 *)(*local_200 + (ulong)param_5) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar26 + lVar15) >> 0x12 & 0x3ff));
    lVar4 = lVar16 + lVar22 * 0x194c + lVar25 * 0xb50;
    *(undefined1 *)(lVar3 + 0xe) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar26 - lVar15) >> 0x12 & 0x3ff));
    lVar18 = lVar18 + ((long)iVar6 * 0x249d + (long)iVar6 * -0xdfc) * -2;
    *(undefined1 *)(lVar3 + 1) = *(undefined1 *)(lVar29 + ((ulong)(lVar4 + lVar20) >> 0x12 & 0x3ff))
    ;
    lVar12 = (lVar13 + lVar21) * 0x1268;
    iVar6 = piVar23[2];
    lVar26 = lVar18 + lVar25 * 0x16a0;
    lVar13 = (lVar13 - lVar21) * 0x2731 + lVar28 * -0x2731;
    *(undefined1 *)(lVar3 + 0xd) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar4 - lVar20) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar3 + 2) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar26 + lVar13) >> 0x12 & 0x3ff));
    lVar4 = lVar16 + lVar22 * -0x2ace + lVar25 * 0x176 + (long)iVar6 * 0x2e13;
    lVar15 = lVar12 + (long)iVar5 * 0xf39 + lVar28 * -0x2731 + (long)iVar7 * -0x1a9a;
    *(undefined1 *)(lVar3 + 0xc) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar26 - lVar13) >> 0x12 & 0x3ff));
    lVar14 = lVar14 + (iVar7 - lVar21) * -0x45a4;
    lVar26 = lVar10 + lVar22 * -0x194c + lVar25 * 0xb50;
    *(undefined1 *)(lVar3 + 3) = *(undefined1 *)(lVar29 + ((ulong)(lVar4 + lVar15) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar3 + 0xb) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar4 - lVar15) >> 0x12 & 0x3ff));
    iVar8 = piVar23[7];
    *(undefined1 *)(lVar3 + 4) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar26 + lVar14) >> 0x12 & 0x3ff));
    lVar4 = lVar12 + (long)iVar8 * -0x1bd1 + lVar28 * 0x2731 + (long)iVar7 * -0x2b0a;
    lVar10 = lVar10 + lVar22 * -0x1182 + lVar25 * -0xcc7;
    *(undefined1 *)(lVar3 + 10) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar26 - lVar14) >> 0x12 & 0x3ff));
    lVar26 = lVar16 + lVar22 * 0x1182 + lVar25 * -0xcc7 + (long)iVar6 * -0x2e13;
    *(undefined1 *)(lVar3 + 5) = *(undefined1 *)(lVar29 + ((ulong)(lVar10 + lVar4) >> 0x12 & 0x3ff))
    ;
    lVar22 = lVar19 + (long)iVar5 * -0x2399 + (long)iVar7 * -0x1a9a;
    *(undefined1 *)(lVar3 + 9) = *(undefined1 *)(lVar29 + ((ulong)(lVar10 - lVar4) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar3 + 6) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar26 + lVar22) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar3 + 8) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar26 - lVar22) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar3 + 7) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar18 + lVar25 * -0x2d40) >> 0x12 & 0x3ff));
    piVar23 = (int *)(piVar2);
    local_200 = (long *)(local_200 + 1);
  } while (piVar2 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_15x15(0x8b0aa8UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_15x15));
