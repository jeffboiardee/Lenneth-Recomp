#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_8x16 @ 0x9b35c4

void jpeg_idct_8x16(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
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
  long lVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  long lVar25;
  long lVar26;
  long lVar27;
  int *piVar28;
  long lVar29;
  long lVar30;
  long lVar31;
  short *psVar32;
  undefined1 *puVar33;
  long lVar34;
  long lVar35;
  long lVar36;
  long lVar37;
  undefined1 uStack0000000000000000;
  int local_200;
  undefined1 local_1fc [28];
  undefined4 local_1e0 [8];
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
  psVar32 = (short *)(param_3);
  puVar33 = (undefined1 *)(local_1fc);
  piVar28 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar32 + 1);
    iVar3 = (int)(intptr_t)psVar32[0x18] * piVar28[0x18];
    iVar4 = (int)(intptr_t)psVar32[0x28] * piVar28[0x28];
    iVar5 = (int)(intptr_t)psVar32[8] * piVar28[8];
    iVar6 = (int)(intptr_t)psVar32[0x38] * piVar28[0x38];
    lVar10 = (long)iVar3;
    lVar17 = (long)iVar4;
    lVar13 = (long)iVar5;
    lVar21 = (long)iVar6;
    lVar15 = (lVar13 + lVar10) * 0x2b4e;
    iVar7 = (int)(intptr_t)psVar32[0x20] * piVar28[0x20];
    lVar36 = (lVar13 + lVar17) * 0x27e9;
    lVar30 = (lVar13 - lVar21) * 0x1cb6;
    lVar27 = (lVar13 + lVar17) * 0x1555;
    iVar8 = (int)(intptr_t)psVar32[0x10] * piVar28[0x10];
    lVar31 = (lVar13 + lVar21) * 0x22fc;
    lVar11 = (lVar10 + lVar17) * 0x470;
    lVar19 = (lVar13 - lVar10) * 0xd23;
    lVar14 = (lVar17 - lVar10) * 0x2d09;
    iVar9 = (int)(intptr_t)psVar32[0x30] * piVar28[0x30];
    lVar16 = (lVar10 + lVar21) * -0x1555;
    lVar26 = (lVar10 + lVar21) * -0x27e9;
    lVar10 = (-(ulong)((uint)((int)*psVar32 * *piVar28) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar32 * *piVar28) << 0xd) + 0x400;
    lVar37 = ((long)iVar8 - (long)iVar9) * 0x8d4;
    lVar22 = ((long)iVar8 - (long)iVar9) * 0x2c63;
    lVar13 = lVar14 + (long)iVar3 * 0x3f1a + lVar19 + lVar26;
    lVar35 = lVar22 + (long)iVar9 * 0x5203;
    lVar34 = lVar37 + (long)iVar8 * 0x1ccd;
    lVar22 = lVar22 + (long)iVar8 * -0x133e;
    lVar23 = lVar10 + (long)iVar7 * 0x29cf;
    lVar18 = lVar10 + (long)iVar7 * -0x29cf;
    lVar20 = lVar23 + lVar35;
    lVar37 = lVar37 + (long)iVar9 * -0x1050;
    lVar12 = lVar18 + lVar37;
    lVar23 = lVar23 - lVar35;
    lVar35 = (lVar21 - lVar17) * 0xd23;
    lVar18 = lVar18 - lVar37;
    lVar37 = (lVar17 + lVar21) * -0x2b4e;
    lVar25 = lVar15 + lVar36 + lVar31 + (long)iVar5 * -0x492a;
    lVar17 = lVar10 + (long)iVar7 * 0x1151;
    lVar10 = lVar10 + (long)iVar7 * -0x1151;
    lVar24 = lVar30 + lVar27 + lVar19 + (long)iVar5 * -0x3abe;
    lVar19 = lVar10 + lVar22;
    lVar14 = lVar14 + (long)iVar4 * -0x1886 + lVar27 + lVar35;
    lVar21 = lVar17 + lVar34;
    lVar10 = lVar10 - lVar22;
    lVar22 = lVar16 + (long)iVar6 * 0x2218 + lVar31 + lVar37;
    lVar35 = lVar26 + (long)iVar6 * 0x6485 + lVar30 + lVar35;
    lVar16 = lVar11 + (long)iVar3 * 0x24d + lVar15 + lVar16;
    lVar37 = lVar11 + (long)iVar4 * -0x2406 + lVar36 + lVar37;
    lVar17 = lVar17 - lVar34;
    *(int *)(puVar33 + -4) = (int)(lVar20 + lVar25 >> 0xb);
    *(int *)(puVar33 + 0x9c) = (int)(lVar10 + lVar14 >> 0xb);
    *(int *)(puVar33 + 0x5c) = (int)(lVar12 + lVar22 >> 0xb);
    *(int *)(puVar33 + 0x1dc) = (int)(lVar20 - lVar25 >> 0xb);
    *(int *)(puVar33 + 0x1c) = (int)(lVar21 + lVar16 >> 0xb);
    *(int *)(puVar33 + 0x1bc) = (int)(lVar21 - lVar16 >> 0xb);
    *(int *)(puVar33 + 0x3c) = (int)(lVar19 + lVar37 >> 0xb);
    *(int *)(puVar33 + 0x19c) = (int)(lVar19 - lVar37 >> 0xb);
    *(int *)(puVar33 + 0x17c) = (int)(lVar12 - lVar22 >> 0xb);
    *(int *)(puVar33 + 0x7c) = (int)(lVar18 + lVar35 >> 0xb);
    *(int *)(puVar33 + 0x15c) = (int)(lVar18 - lVar35 >> 0xb);
    *(int *)(puVar33 + 0x13c) = (int)(lVar10 - lVar14 >> 0xb);
    *(int *)(puVar33 + 0xbc) = (int)(lVar17 + lVar13 >> 0xb);
    *(int *)(puVar33 + 0x11c) = (int)(lVar17 - lVar13 >> 0xb);
    *(int *)(puVar33 + 0xdc) = (int)(lVar23 + lVar24 >> 0xb);
    *(int *)(puVar33 + 0xfc) = (int)(lVar23 - lVar24 >> 0xb);
    psVar32 = (short *)(psVar1);
    puVar33 = (undefined1 *)(puVar33 + 4);
    piVar28 = (int *)(piVar28 + 1);
  } while (psVar1 != param_3 + 8);
  piVar28 = (int *)(&local_200);
  do {
    iVar3 = piVar28[7];
    piVar2 = (int *)(piVar28 + 8);
    iVar4 = piVar28[3];
    iVar5 = piVar28[1];
    lVar10 = (long)iVar3 + (long)iVar4;
    lVar13 = (long)piVar28[5] + (long)iVar5;
    lVar21 = (lVar10 + lVar13) * 0x25a1;
    lVar16 = lVar21 + lVar13 * -0xc7c;
    lVar22 = ((long)iVar3 + (long)iVar5) * -0x1ccd;
    lVar20 = ((long)piVar28[6] + (long)piVar28[2]) * 0x1151;
    lVar35 = lVar20 + (long)piVar28[2] * 0x187e;
    lVar17 = ((long)*piVar28 + 0x4010 + (long)piVar28[4]) * 0x2000;
    lVar14 = lVar22 + lVar16 + (long)iVar5 * 0x300b;
    lVar21 = lVar21 + lVar10 * -0x3ec5;
    lVar10 = lVar17 + lVar35;
    lVar23 = *param_4;
    lVar12 = (((long)*piVar28 + 0x4010) - (long)piVar28[4]) * 0x2000;
    lVar19 = ((long)piVar28[5] + (long)iVar4) * -0x5203;
    lVar20 = lVar20 + (long)piVar28[6] * -0x3b21;
    lVar37 = lVar19 + lVar21 + (long)iVar4 * 0x6254;
    *(undefined1 *)(lVar23 + (ulong)param_5) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar10 + lVar14) >> 0x12 & 0x3ff));
    lVar13 = lVar12 + lVar20;
    lVar23 = lVar23 + (ulong)param_5;
    lVar12 = lVar12 - lVar20;
    iVar4 = piVar28[5];
    *(undefined1 *)(lVar23 + 7) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar10 - lVar14) >> 0x12 & 0x3ff));
    lVar10 = lVar19 + lVar16 + (long)iVar4 * 0x41b3;
    *(undefined1 *)(lVar23 + 1) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar13 + lVar37) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar23 + 6) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar13 - lVar37) >> 0x12 & 0x3ff));
    lVar13 = lVar22 + lVar21 + (long)iVar3 * 0x98e;
    lVar17 = lVar17 - lVar35;
    *(undefined1 *)(lVar23 + 2) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar12 + lVar10) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar23 + 5) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar12 - lVar10) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar23 + 3) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar17 + lVar13) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar23 + 4) =
         *(undefined1 *)(lVar29 + ((ulong)(lVar17 - lVar13) >> 0x12 & 0x3ff));
    param_4 = param_4 + 1;
    piVar28 = (int *)(piVar2);
  } while (piVar2 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_8x16(0x8b35c4UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_8x16));
