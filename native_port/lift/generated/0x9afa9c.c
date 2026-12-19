#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_12x12 @ 0x9afa9c

void jpeg_idct_12x12(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  int *piVar2;
  long lVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  ulong uVar9;
  long lVar10;
  short *psVar11;
  long lVar12;
  long lVar13;
  ulong uVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  undefined1 *puVar25;
  int *piVar26;
  long lVar27;
  long lVar28;
  undefined1 uStack0000000000000000;
  int local_180;
  undefined1 local_17c [28];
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
  
  lVar27 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar11 = (short *)(param_3);
  puVar25 = (undefined1 *)(local_17c);
  piVar26 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar11 + 1);
    iVar5 = (int)(intptr_t)psVar11[8] * piVar26[8];
    iVar6 = (int)(intptr_t)psVar11[0x38] * piVar26[0x38];
    lVar18 = (long)((int)(intptr_t)psVar11[0x28] * piVar26[0x28]);
    iVar7 = (int)(intptr_t)psVar11[0x18] * piVar26[0x18];
    lVar15 = iVar5 + lVar18;
    lVar16 = (long)iVar6;
    lVar12 = iVar5 - lVar16;
    lVar19 = (lVar15 + lVar16) * 0x1b8d;
    lVar17 = (lVar18 + lVar16) * -0x2175;
    lVar21 = lVar19 + lVar15 * 0x8a0 + lVar15 * -0x45;
    uVar8 = (int)(intptr_t)psVar11[0x10] * piVar26[0x10];
    uVar14 = -(ulong)((uint)((int)(intptr_t)psVar11[0x30] * piVar26[0x30]) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)(intptr_t)psVar11[0x30] * piVar26[0x30]) << 0xd;
    uVar9 = -(ulong)(uVar8 >> 0x1f) & 0xffffe00000000000 | (ulong)uVar8 << 0xd;
    lVar22 = (lVar12 + (iVar7 - lVar18)) * 0x1151;
    lVar24 = uVar9 - uVar14;
    lVar20 = lVar21 + (long)iVar7 * 0x29cf + (long)iVar5 * 0x8f7;
    lVar15 = (-(ulong)((uint)((int)*psVar11 * *piVar26) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar11 * *piVar26) << 0xd) + 0x400;
    lVar16 = lVar15 + (long)((int)(intptr_t)psVar11[0x20] * piVar26[0x20]) * 0x2731;
    lVar3 = (long)(int)uVar8 * 0x2bb6 + uVar14;
    lVar13 = lVar22 + lVar12 * 0x187e;
    lVar23 = ((long)(int)uVar8 * 0x2bb6 - uVar9) - uVar14;
    lVar10 = lVar15 + (long)((int)(intptr_t)psVar11[0x20] * piVar26[0x20]) * -0x2731;
    lVar12 = lVar15 + lVar24;
    lVar22 = lVar22 + (iVar7 - lVar18) * -0x3b21;
    lVar15 = lVar15 - lVar24;
    lVar18 = lVar16 + lVar3;
    lVar21 = lVar17 + (long)iVar7 * -0x1151 + (long)((int)(intptr_t)psVar11[0x28] * piVar26[0x28]) * -0x2f50 +
             lVar21;
    lVar24 = lVar10 + lVar23;
    lVar17 = lVar19 + (long)iVar7 * -0x29cf + (long)iVar6 * 0x32c6 + lVar17;
    lVar10 = lVar10 - lVar23;
    lVar16 = lVar16 - lVar3;
    lVar19 = (long)iVar7 * -0x1151 + (long)iVar5 * -0x15a4 + (long)iVar6 * -0x3f74 + lVar19;
    *(int *)(puVar25 + 0x13c) = (int)(lVar12 - lVar13 >> 0xb);
    *(int *)(puVar25 + 0x3c) = (int)(lVar24 + lVar21 >> 0xb);
    *(int *)(puVar25 + 0xfc) = (int)(lVar10 - lVar17 >> 0xb);
    *(int *)(puVar25 + -4) = (int)(lVar18 + lVar20 >> 0xb);
    *(int *)(puVar25 + 0x15c) = (int)(lVar18 - lVar20 >> 0xb);
    *(int *)(puVar25 + 0x1c) = (int)(lVar12 + lVar13 >> 0xb);
    *(int *)(puVar25 + 0x11c) = (int)(lVar24 - lVar21 >> 0xb);
    *(int *)(puVar25 + 0x5c) = (int)(lVar10 + lVar17 >> 0xb);
    *(int *)(puVar25 + 0x7c) = (int)(lVar15 + lVar22 >> 0xb);
    *(int *)(puVar25 + 0xdc) = (int)(lVar15 - lVar22 >> 0xb);
    *(int *)(puVar25 + 0x9c) = (int)(lVar16 + lVar19 >> 0xb);
    *(int *)(puVar25 + 0xbc) = (int)(lVar16 - lVar19 >> 0xb);
    psVar11 = (short *)(psVar1);
    puVar25 = (undefined1 *)(puVar25 + 4);
    piVar26 = (int *)(piVar26 + 1);
  } while (psVar1 != param_3 + 8);
  piVar26 = (int *)(&local_180);
  do {
    iVar5 = piVar26[1];
    piVar2 = (int *)(piVar26 + 8);
    iVar6 = piVar26[5];
    lVar24 = (long)piVar26[7];
    iVar7 = piVar26[3];
    lVar28 = (long)iVar6;
    lVar15 = iVar5 + lVar28;
    uVar8 = piVar26[2];
    iVar4 = piVar26[4];
    lVar17 = (lVar15 + lVar24) * 0x1b8d;
    lVar22 = (long)piVar26[6];
    lVar21 = lVar17 + lVar15 * 0x8a0 + lVar15 * -0x45;
    lVar13 = ((long)*piVar26 + 0x4010) * 0x2000;
    lVar15 = (long)(int)uVar8 * 0x2bb6 + lVar22 * 0x2000;
    lVar18 = iVar5 - lVar24;
    lVar23 = lVar21 + (long)iVar7 * 0x29cf + (long)iVar5 * 0x8f7;
    lVar16 = lVar13 + (long)iVar4 * 0x2731;
    lVar3 = lVar16 + lVar15;
    lVar12 = *param_4;
    lVar19 = (lVar18 + (iVar7 - lVar28)) * 0x1151;
    lVar10 = (ulong)uVar8 * 0x2000 + lVar22 * -0x2000;
    lVar20 = lVar19 + lVar18 * 0x187e;
    *(undefined1 *)(lVar12 + (ulong)param_5) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar3 + lVar23) >> 0x12 & 0x3ff));
    lVar12 = lVar12 + (ulong)param_5;
    lVar18 = lVar13 + lVar10;
    lVar24 = (lVar28 + lVar24) * -0x2175;
    *(undefined1 *)(lVar12 + 0xb) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar3 - lVar23) >> 0x12 & 0x3ff));
    lVar23 = (long)(int)uVar8 * 0x2bb6 + (ulong)uVar8 * -0x2000 + lVar22 * -0x2000;
    lVar22 = lVar13 + (long)iVar4 * -0x2731;
    *(undefined1 *)(lVar12 + 1) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar18 + lVar20) >> 0x12 & 0x3ff));
    lVar3 = lVar22 + lVar23;
    lVar21 = lVar24 + (long)iVar7 * -0x1151 + (long)iVar6 * -0x2f50 + lVar21;
    *(undefined1 *)(lVar12 + 10) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar18 - lVar20) >> 0x12 & 0x3ff));
    iVar6 = piVar26[7];
    lVar22 = lVar22 - lVar23;
    *(undefined1 *)(lVar12 + 2) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar3 + lVar21) >> 0x12 & 0x3ff));
    lVar24 = lVar17 + (long)iVar7 * -0x29cf + (long)iVar6 * 0x32c6 + lVar24;
    *(undefined1 *)(lVar12 + 9) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar3 - lVar21) >> 0x12 & 0x3ff));
    lVar19 = lVar19 + (iVar7 - lVar28) * -0x3b21;
    *(undefined1 *)(lVar12 + 3) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar22 + lVar24) >> 0x12 & 0x3ff));
    lVar13 = lVar13 - lVar10;
    *(undefined1 *)(lVar12 + 8) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar22 - lVar24) >> 0x12 & 0x3ff));
    iVar6 = piVar26[7];
    lVar16 = lVar16 - lVar15;
    *(undefined1 *)(lVar12 + 4) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar13 + lVar19) >> 0x12 & 0x3ff));
    lVar17 = (long)iVar7 * -0x1151 + (long)iVar5 * -0x15a4 + (long)iVar6 * -0x3f74 + lVar17;
    *(undefined1 *)(lVar12 + 7) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar13 - lVar19) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar12 + 5) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar16 + lVar17) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar12 + 6) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar16 - lVar17) >> 0x12 & 0x3ff));
    param_4 = param_4 + 1;
    piVar26 = (int *)(piVar2);
  } while (piVar2 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_12x12(0x8afa9cUL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_12x12));
