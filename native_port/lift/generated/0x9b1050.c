#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_16x16 @ 0x9b1050

void jpeg_idct_16x16(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  int *piVar2;
  long lVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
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
  long lVar28;
  long lVar29;
  short *psVar30;
  long lVar31;
  long lVar32;
  long lVar33;
  long lVar34;
  int *piVar35;
  long lVar36;
  undefined1 *puVar37;
  undefined1 uStack0000000000000000;
  long *local_240;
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
  
  lVar31 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar30 = (short *)(param_3);
  piVar35 = (int *)(*(int **)(param_2 + 0x58));
  puVar37 = (undefined1 *)(local_1fc);
  do {
    psVar1 = (short *)(psVar30 + 1);
    iVar4 = (int)(intptr_t)psVar30[0x18] * piVar35[0x18];
    iVar5 = (int)(intptr_t)psVar30[0x28] * piVar35[0x28];
    iVar6 = (int)(intptr_t)psVar30[8] * piVar35[8];
    iVar7 = (int)(intptr_t)psVar30[0x38] * piVar35[0x38];
    lVar11 = (long)iVar4;
    lVar18 = (long)iVar5;
    lVar13 = (long)iVar6;
    lVar21 = (long)iVar7;
    lVar16 = (lVar13 + lVar11) * 0x2b4e;
    iVar8 = (int)(intptr_t)psVar30[0x20] * piVar35[0x20];
    lVar34 = (lVar13 + lVar18) * 0x27e9;
    lVar28 = (lVar13 - lVar21) * 0x1cb6;
    lVar27 = (lVar13 + lVar18) * 0x1555;
    iVar9 = (int)(intptr_t)psVar30[0x10] * piVar35[0x10];
    lVar29 = (lVar13 + lVar21) * 0x22fc;
    lVar12 = (lVar11 + lVar18) * 0x470;
    lVar20 = (lVar13 - lVar11) * 0xd23;
    lVar14 = (lVar18 - lVar11) * 0x2d09;
    iVar10 = (int)(intptr_t)psVar30[0x30] * piVar35[0x30];
    lVar17 = (lVar11 + lVar21) * -0x1555;
    lVar26 = (lVar11 + lVar21) * -0x27e9;
    lVar11 = (-(ulong)((uint)((int)*psVar30 * *piVar35) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar30 * *piVar35) << 0xd) + 0x400;
    lVar36 = ((long)iVar9 - (long)iVar10) * 0x8d4;
    lVar22 = ((long)iVar9 - (long)iVar10) * 0x2c63;
    lVar13 = lVar14 + (long)iVar4 * 0x3f1a + lVar20 + lVar26;
    lVar33 = lVar22 + (long)iVar10 * 0x5203;
    lVar32 = lVar36 + (long)iVar9 * 0x1ccd;
    lVar22 = lVar22 + (long)iVar9 * -0x133e;
    lVar23 = lVar11 + (long)iVar8 * 0x29cf;
    lVar19 = lVar11 + (long)iVar8 * -0x29cf;
    lVar3 = lVar23 + lVar33;
    lVar36 = lVar36 + (long)iVar10 * -0x1050;
    lVar15 = lVar19 + lVar36;
    lVar23 = lVar23 - lVar33;
    lVar33 = (lVar21 - lVar18) * 0xd23;
    lVar19 = lVar19 - lVar36;
    lVar36 = (lVar18 + lVar21) * -0x2b4e;
    lVar25 = lVar16 + lVar34 + lVar29 + (long)iVar6 * -0x492a;
    lVar18 = lVar11 + (long)iVar8 * 0x1151;
    lVar11 = lVar11 + (long)iVar8 * -0x1151;
    lVar24 = lVar28 + lVar27 + lVar20 + (long)iVar6 * -0x3abe;
    lVar20 = lVar11 + lVar22;
    lVar14 = lVar14 + (long)iVar5 * -0x1886 + lVar27 + lVar33;
    lVar21 = lVar18 + lVar32;
    lVar11 = lVar11 - lVar22;
    lVar22 = lVar17 + (long)iVar7 * 0x2218 + lVar29 + lVar36;
    lVar33 = lVar26 + (long)iVar7 * 0x6485 + lVar28 + lVar33;
    lVar17 = lVar12 + (long)iVar4 * 0x24d + lVar16 + lVar17;
    lVar36 = lVar12 + (long)iVar5 * -0x2406 + lVar34 + lVar36;
    lVar18 = lVar18 - lVar32;
    *(int *)(puVar37 + -4) = (int)(lVar3 + lVar25 >> 0xb);
    *(int *)(puVar37 + 0x9c) = (int)(lVar11 + lVar14 >> 0xb);
    *(int *)(puVar37 + 0x5c) = (int)(lVar15 + lVar22 >> 0xb);
    *(int *)(puVar37 + 0x1dc) = (int)(lVar3 - lVar25 >> 0xb);
    *(int *)(puVar37 + 0x1c) = (int)(lVar21 + lVar17 >> 0xb);
    *(int *)(puVar37 + 0x1bc) = (int)(lVar21 - lVar17 >> 0xb);
    *(int *)(puVar37 + 0x3c) = (int)(lVar20 + lVar36 >> 0xb);
    *(int *)(puVar37 + 0x19c) = (int)(lVar20 - lVar36 >> 0xb);
    *(int *)(puVar37 + 0x17c) = (int)(lVar15 - lVar22 >> 0xb);
    *(int *)(puVar37 + 0x7c) = (int)(lVar19 + lVar33 >> 0xb);
    *(int *)(puVar37 + 0x15c) = (int)(lVar19 - lVar33 >> 0xb);
    *(int *)(puVar37 + 0x13c) = (int)(lVar11 - lVar14 >> 0xb);
    *(int *)(puVar37 + 0xbc) = (int)(lVar18 + lVar13 >> 0xb);
    *(int *)(puVar37 + 0x11c) = (int)(lVar18 - lVar13 >> 0xb);
    *(int *)(puVar37 + 0xdc) = (int)(lVar23 + lVar24 >> 0xb);
    *(int *)(puVar37 + 0xfc) = (int)(lVar23 - lVar24 >> 0xb);
    psVar30 = (short *)(psVar1);
    piVar35 = (int *)(piVar35 + 1);
    puVar37 = (undefined1 *)(puVar37 + 4);
  } while (psVar1 != param_3 + 8);
  piVar35 = (int *)(&local_200);
  local_240 = (long *)(param_4);
  do {
    iVar4 = piVar35[1];
    piVar2 = (int *)(piVar35 + 8);
    iVar5 = piVar35[3];
    lVar12 = (long)iVar4;
    lVar33 = (long)piVar35[7];
    lVar24 = (long)iVar5;
    iVar6 = piVar35[4];
    iVar7 = piVar35[2];
    lVar17 = (lVar12 + lVar33) * 0x22fc;
    lVar16 = (long)piVar35[5];
    lVar18 = (lVar12 + lVar24) * 0x2b4e;
    lVar28 = (lVar12 + lVar16) * 0x27e9;
    lVar19 = ((long)iVar7 - (long)piVar35[6]) * 0x2c63;
    lVar36 = ((long)*piVar35 + 0x4010) * 0x2000;
    lVar26 = lVar19 + (long)piVar35[6] * 0x5203;
    lVar11 = lVar36 + (long)iVar6 * 0x29cf;
    lVar14 = lVar18 + lVar28 + lVar17 + (long)iVar4 * -0x492a;
    lVar13 = lVar11 + lVar26;
    lVar20 = (lVar24 + lVar16) * 0x470;
    lVar21 = ((long)iVar7 - (long)piVar35[6]) * 0x8d4;
    lVar23 = lVar36 + (long)iVar6 * 0x1151;
    lVar22 = lVar36 + (long)iVar6 * -0x1151;
    lVar36 = lVar36 + (long)iVar6 * -0x29cf;
    lVar27 = lVar21 + (long)iVar7 * 0x1ccd;
    lVar3 = *local_240 + (ulong)param_5;
    *(undefined1 *)(*local_240 + (ulong)param_5) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar13 + lVar14) >> 0x12 & 0x3ff));
    lVar15 = lVar23 + lVar27;
    lVar25 = (lVar24 + lVar33) * -0x1555;
    lVar18 = lVar20 + (long)iVar5 * 0x24d + lVar18 + lVar25;
    *(undefined1 *)(lVar3 + 0xf) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar13 - lVar14) >> 0x12 & 0x3ff));
    iVar6 = piVar35[5];
    lVar23 = lVar23 - lVar27;
    *(undefined1 *)(lVar3 + 1) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar15 + lVar18) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar3 + 0xe) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar15 - lVar18) >> 0x12 & 0x3ff));
    lVar19 = lVar19 + (long)iVar7 * -0x133e;
    lVar13 = lVar22 + lVar19;
    lVar18 = (lVar16 + lVar33) * -0x2b4e;
    lVar15 = lVar20 + (long)iVar6 * -0x2406 + lVar28 + lVar18;
    lVar21 = lVar21 + (long)piVar35[6] * -0x1050;
    lVar18 = lVar25 + (long)piVar35[7] * 0x2218 + lVar17 + lVar18;
    lVar20 = lVar36 + lVar21;
    *(undefined1 *)(lVar3 + 2) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar13 + lVar15) >> 0x12 & 0x3ff));
    lVar17 = (lVar12 - lVar33) * 0x1cb6;
    iVar6 = piVar35[7];
    lVar14 = (lVar24 + lVar33) * -0x27e9;
    *(undefined1 *)(lVar3 + 0xd) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar13 - lVar15) >> 0x12 & 0x3ff));
    lVar15 = (lVar33 - lVar16) * 0xd23;
    lVar36 = lVar36 - lVar21;
    *(undefined1 *)(lVar3 + 3) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar20 + lVar18) >> 0x12 & 0x3ff));
    lVar13 = lVar14 + (long)iVar6 * 0x6485 + lVar17 + lVar15;
    *(undefined1 *)(lVar3 + 0xc) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar20 - lVar18) >> 0x12 & 0x3ff));
    lVar20 = (lVar12 + lVar16) * 0x1555;
    iVar6 = piVar35[5];
    lVar22 = lVar22 - lVar19;
    lVar18 = (lVar16 - lVar24) * 0x2d09;
    *(undefined1 *)(lVar3 + 4) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar36 + lVar13) >> 0x12 & 0x3ff));
    lVar15 = lVar18 + (long)iVar6 * -0x1886 + lVar20 + lVar15;
    *(undefined1 *)(lVar3 + 0xb) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar36 - lVar13) >> 0x12 & 0x3ff));
    lVar13 = (lVar12 - lVar24) * 0xd23;
    *(undefined1 *)(lVar3 + 5) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar22 + lVar15) >> 0x12 & 0x3ff));
    lVar14 = lVar18 + (long)iVar5 * 0x3f1a + lVar13 + lVar14;
    *(undefined1 *)(lVar3 + 10) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar22 - lVar15) >> 0x12 & 0x3ff));
    lVar11 = lVar11 - lVar26;
    lVar13 = lVar17 + lVar20 + lVar13 + (long)iVar4 * -0x3abe;
    *(undefined1 *)(lVar3 + 6) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar23 + lVar14) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar3 + 9) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar23 - lVar14) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar3 + 7) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar11 + lVar13) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar3 + 8) =
         *(undefined1 *)(lVar31 + ((ulong)(lVar11 - lVar13) >> 0x12 & 0x3ff));
    piVar35 = (int *)(piVar2);
    local_240 = (long *)(local_240 + 1);
  } while (piVar2 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_16x16(0x8b1050UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_16x16));
