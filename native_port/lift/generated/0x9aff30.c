#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_13x13 @ 0x9aff30

void jpeg_idct_13x13(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  long lVar2;
  int *piVar3;
  long lVar4;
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
  undefined1 *puVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  int *piVar24;
  short *psVar25;
  long lVar26;
  long lVar27;
  long lVar28;
  long lVar29;
  long lVar30;
  long lVar31;
  undefined1 uStack0000000000000000;
  long *local_1f0;
  int local_1a0;
  undefined1 local_19c [28];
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
  
  lVar26 = *(long *)(param_1 + 0x1b8) + -0x180;
  puVar20 = (undefined1 *)(local_19c);
  piVar24 = (int *)(*(int **)(param_2 + 0x58));
  psVar25 = (short *)(param_3);
  do {
    psVar1 = (short *)(psVar25 + 1);
    lVar11 = (long)((int)(intptr_t)psVar25[0x20] * piVar24[0x20]) - (long)((int)(intptr_t)psVar25[0x30] * piVar24[0x30])
    ;
    lVar4 = (long)((int)(intptr_t)psVar25[0x20] * piVar24[0x20]) + (long)((int)(intptr_t)psVar25[0x30] * piVar24[0x30]);
    iVar6 = (int)(intptr_t)psVar25[0x18] * piVar24[0x18];
    iVar7 = (int)(intptr_t)psVar25[8] * piVar24[8];
    iVar8 = (int)(intptr_t)psVar25[0x28] * piVar24[0x28];
    lVar16 = (long)iVar6;
    lVar28 = (long)iVar7;
    lVar15 = (long)iVar8;
    iVar9 = (int)(intptr_t)psVar25[0x38] * piVar24[0x38];
    iVar10 = (int)(intptr_t)psVar25[0x10] * piVar24[0x10];
    lVar21 = (long)iVar9;
    lVar2 = (-(ulong)((uint)((int)*psVar25 * *piVar24) >> 0x1f) & 0xffffe00000000000 |
            (ulong)(uint)((int)*psVar25 * *piVar24) << 0xd) + 0x400;
    lVar27 = (lVar28 + lVar16) * 0x2a50;
    lVar22 = (lVar28 + lVar15) * 0x253e;
    lVar13 = lVar11 * 0x319 + lVar2;
    lVar29 = (lVar28 + lVar21) * 0xad5;
    lVar30 = lVar13 + lVar11 * 0xc7c;
    lVar31 = (lVar15 - lVar16) * 0x1e02;
    lVar18 = (lVar28 + lVar21) * 0x1e02;
    lVar23 = (lVar16 + lVar15) * -0xad5;
    lVar17 = (lVar16 + lVar21) * -0x253e;
    lVar28 = (lVar15 + lVar21) * -0x1508;
    lVar15 = lVar4 * 0x24f9 + (long)iVar10 * 0x2bf1 + lVar13;
    lVar13 = (long)iVar10 * 0x100c + lVar4 * -0x24f9 + lVar13;
    lVar12 = lVar11 * 0x1dfe - lVar2;
    lVar19 = lVar30 + lVar4 * -0xa20 + (long)iVar10 * 0x21e0;
    lVar14 = ((long)iVar10 * -0x574 + lVar4 * -0xdf2) - lVar12;
    lVar12 = (lVar4 * 0xdf2 + (long)iVar10 * -0x19b5) - lVar12;
    lVar16 = lVar29 + (long)iVar7 * 0xa33 + (long)iVar6 * -0xeea + lVar31;
    lVar29 = lVar31 + (long)iVar8 * 0xc4e + (long)iVar9 * -0x37c1 + lVar29;
    lVar21 = lVar23 + (long)iVar6 * 0x1acb + lVar27 + lVar17;
    lVar27 = lVar27 + lVar22 + lVar18 + (long)iVar7 * -0x40a5;
    lVar30 = lVar4 * 0xa20 + (long)iVar10 * -0x2812 + lVar30;
    lVar4 = lVar17 + (long)iVar9 * 0x4694 + lVar18 + lVar28;
    lVar28 = lVar23 + (long)iVar8 * -0x324f + lVar22 + lVar28;
    *(int *)(puVar20 + 0x1c) = (int)(lVar19 + lVar21 >> 0xb);
    *(int *)(puVar20 + -4) = (int)(lVar15 + lVar27 >> 0xb);
    *(int *)(puVar20 + 0x17c) = (int)(lVar15 - lVar27 >> 0xb);
    *(int *)(puVar20 + 0x15c) = (int)(lVar19 - lVar21 >> 0xb);
    *(int *)(puVar20 + 0x3c) = (int)(lVar13 + lVar28 >> 0xb);
    *(int *)(puVar20 + 0x13c) = (int)(lVar13 - lVar28 >> 0xb);
    *(int *)(puVar20 + 0x5c) = (int)(lVar14 + lVar4 >> 0xb);
    *(int *)(puVar20 + 0x11c) = (int)(lVar14 - lVar4 >> 0xb);
    *(int *)(puVar20 + 0xfc) = (int)(lVar12 - lVar16 >> 0xb);
    *(int *)(puVar20 + 0x7c) = (int)(lVar12 + lVar16 >> 0xb);
    *(int *)(puVar20 + 0x9c) = (int)(lVar30 + lVar29 >> 0xb);
    *(int *)(puVar20 + 0xdc) = (int)(lVar30 - lVar29 >> 0xb);
    *(int *)(puVar20 + 0xbc) = (int)(lVar2 + (lVar11 - iVar10) * 0x2d41 >> 0xb);
    puVar20 = (undefined1 *)(puVar20 + 4);
    piVar24 = (int *)(piVar24 + 1);
    psVar25 = (short *)(psVar1);
  } while (psVar1 != param_3 + 8);
  piVar24 = (int *)(&local_1a0);
  local_1f0 = (long *)(param_4);
  do {
    iVar6 = piVar24[1];
    piVar3 = (int *)(piVar24 + 8);
    lVar30 = (long)piVar24[3];
    lVar14 = (long)iVar6;
    iVar7 = piVar24[5];
    iVar8 = piVar24[7];
    lVar22 = (long)iVar7;
    lVar18 = (long)iVar8;
    lVar19 = (long)piVar24[4] - (long)piVar24[6];
    lVar15 = (lVar14 + lVar30) * 0x2a50;
    iVar5 = *piVar24;
    lVar11 = (lVar14 + lVar22) * 0x253e;
    iVar9 = piVar24[2];
    lVar2 = (long)piVar24[4] + (long)piVar24[6];
    lVar28 = (lVar14 + lVar18) * 0x1e02;
    lVar17 = ((long)iVar5 + 0x4010) * 0x2000;
    lVar16 = lVar19 * 0x319 + lVar17;
    lVar29 = lVar15 + lVar11 + lVar28 + (long)iVar6 * -0x40a5;
    lVar4 = lVar2 * 0x24f9 + (long)iVar9 * 0x2bf1 + lVar16;
    lVar13 = *local_1f0;
    iVar10 = piVar24[3];
    lVar12 = (lVar30 + lVar22) * -0xad5;
    lVar21 = lVar16 + lVar19 * 0xc7c;
    lVar27 = (lVar30 + lVar18) * -0x253e;
    *(undefined1 *)(lVar13 + (ulong)param_5) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar4 + lVar29) >> 0x12 & 0x3ff));
    lVar15 = lVar12 + (long)iVar10 * 0x1acb + lVar15 + lVar27;
    lVar23 = lVar21 + lVar2 * -0xa20 + (long)iVar9 * 0x21e0;
    lVar13 = lVar13 + (ulong)param_5;
    *(undefined1 *)(lVar13 + 0xc) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar4 - lVar29) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar13 + 1) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar23 + lVar15) >> 0x12 & 0x3ff));
    lVar29 = (lVar22 + lVar18) * -0x1508;
    *(undefined1 *)(lVar13 + 0xb) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar23 - lVar15) >> 0x12 & 0x3ff));
    lVar16 = (long)iVar9 * 0x100c + lVar2 * -0x24f9 + lVar16;
    lVar4 = lVar12 + (long)iVar7 * -0x324f + lVar11 + lVar29;
    *(undefined1 *)(lVar13 + 2) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar16 + lVar4) >> 0x12 & 0x3ff));
    lVar11 = lVar19 * 0x1dfe + ((long)iVar5 + 0x4010) * -0x2000;
    lVar12 = ((long)iVar9 * -0x574 + lVar2 * -0xdf2) - lVar11;
    lVar29 = lVar27 + (long)iVar8 * 0x4694 + lVar28 + lVar29;
    lVar15 = (lVar14 + lVar18) * 0xad5;
    iVar10 = piVar24[3];
    *(undefined1 *)(lVar13 + 10) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar16 - lVar4) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar13 + 3) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar12 + lVar29) >> 0x12 & 0x3ff));
    lVar16 = (lVar22 - lVar30) * 0x1e02;
    *(undefined1 *)(lVar13 + 9) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar12 - lVar29) >> 0x12 & 0x3ff));
    lVar11 = (lVar2 * 0xdf2 + (long)iVar9 * -0x19b5) - lVar11;
    lVar4 = lVar15 + (long)iVar6 * 0xa33 + (long)iVar10 * -0xeea + lVar16;
    lVar21 = lVar2 * 0xa20 + (long)iVar9 * -0x2812 + lVar21;
    *(undefined1 *)(lVar13 + 4) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar11 + lVar4) >> 0x12 & 0x3ff));
    lVar15 = lVar16 + (long)iVar7 * 0xc4e + (long)iVar8 * -0x37c1 + lVar15;
    *(undefined1 *)(lVar13 + 8) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar11 - lVar4) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar13 + 5) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar21 + lVar15) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar13 + 7) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar21 - lVar15) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar13 + 6) =
         *(undefined1 *)(lVar26 + ((ulong)(lVar17 + (lVar19 - iVar9) * 0x2d41) >> 0x12 & 0x3ff));
    piVar24 = (int *)(piVar3);
    local_1f0 = (long *)(local_1f0 + 1);
  } while (piVar3 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_13x13(0x8aff30UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_13x13));
