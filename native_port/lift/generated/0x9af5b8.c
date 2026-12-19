#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_11x11 @ 0x9af5b8

void jpeg_idct_11x11(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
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
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  undefined1 *puVar25;
  int *piVar26;
  long lVar27;
  undefined1 uStack0000000000000000;
  int local_160;
  undefined1 local_15c [28];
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
  psVar10 = (short *)(param_3);
  puVar25 = (undefined1 *)(local_15c);
  piVar26 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar10 + 1);
    iVar3 = (int)(intptr_t)psVar10[0x18] * piVar26[0x18];
    iVar4 = (int)(intptr_t)psVar10[0x20] * piVar26[0x20];
    iVar5 = (int)(intptr_t)psVar10[0x30] * piVar26[0x30];
    iVar6 = (int)(intptr_t)psVar10[0x10] * piVar26[0x10];
    iVar7 = (int)(intptr_t)psVar10[0x28] * piVar26[0x28];
    iVar8 = (int)(intptr_t)psVar10[0x38] * piVar26[0x38];
    lVar22 = (long)iVar3;
    lVar19 = (long)iVar4;
    lVar17 = (long)((int)(intptr_t)psVar10[8] * piVar26[8]);
    lVar11 = (long)iVar7;
    lVar14 = (long)iVar6 + (long)iVar5;
    lVar15 = (long)iVar8;
    lVar23 = lVar14 - lVar19;
    lVar20 = (lVar19 - iVar5) * 0x517e;
    lVar21 = (lVar17 + lVar22) * 0x1c6a;
    lVar16 = (lVar17 + lVar22 + lVar11 + lVar15) * 0xcc0;
    lVar24 = (lVar17 + lVar11) * 0x1574;
    lVar12 = lVar16 + (lVar22 + lVar11) * -0x2537;
    lVar9 = (-(ulong)((uint)((int)*psVar10 * *piVar26) >> 0x1f) & 0xffffe00000000000 |
            (ulong)(uint)((int)*psVar10 * *piVar26) << 0xd) + 0x400 + lVar23 * 0x2b6c;
    lVar19 = (lVar19 - iVar6) * 0xdc9;
    lVar13 = lVar16 + (lVar17 + lVar15) * 3000;
    lVar17 = lVar9 + lVar14 * -0x24fb;
    lVar14 = lVar9 + (long)iVar6 * -0x306f + lVar19;
    lVar15 = (lVar22 + lVar15) * -0x398b;
    lVar11 = lVar12 + (long)iVar7 * -0x2626 + lVar24;
    lVar18 = lVar20 + lVar19 + lVar9 + (long)iVar4 * -0x3a4c;
    lVar20 = lVar9 + (long)iVar5 * 0x43b5 + lVar20;
    lVar19 = lVar15 + (long)iVar8 * 0x4347 + lVar13;
    lVar22 = lVar17 + (long)iVar5 * -0x193d;
    lVar15 = lVar12 + (long)iVar3 * 0x4258 + lVar21 + lVar15;
    lVar12 = lVar21 + lVar24 + lVar13 + (long)((int)(intptr_t)psVar10[8] * piVar26[8]) * -0x1d8a;
    lVar17 = (long)iVar6 * -0x2c83 + (long)iVar4 * 0x3e39 + lVar17;
    *(int *)(puVar25 + -4) = (int)(lVar20 + lVar12 >> 0xb);
    lVar16 = (long)iVar7 * 0x200b + (long)iVar3 * -0x2ef3 + (long)iVar8 * -0x35ea + lVar16;
    *(int *)(puVar25 + 0x1c) = (int)(lVar18 + lVar15 >> 0xb);
    *(int *)(puVar25 + 0x3c) = (int)(lVar22 + lVar11 >> 0xb);
    *(int *)(puVar25 + 0x5c) = (int)(lVar14 + lVar19 >> 0xb);
    *(int *)(puVar25 + 0x13c) = (int)(lVar20 - lVar12 >> 0xb);
    *(int *)(puVar25 + 0x11c) = (int)(lVar18 - lVar15 >> 0xb);
    *(int *)(puVar25 + 0xfc) = (int)(lVar22 - lVar11 >> 0xb);
    *(int *)(puVar25 + 0xdc) = (int)(lVar14 - lVar19 >> 0xb);
    *(int *)(puVar25 + 0x7c) = (int)(lVar17 + lVar16 >> 0xb);
    *(int *)(puVar25 + 0xbc) = (int)(lVar17 - lVar16 >> 0xb);
    *(int *)(puVar25 + 0x9c) = (int)(lVar9 + lVar23 * -0x58ad >> 0xb);
    psVar10 = (short *)(psVar1);
    puVar25 = (undefined1 *)(puVar25 + 4);
    piVar26 = (int *)(piVar26 + 1);
  } while (psVar1 != param_3 + 8);
  piVar26 = (int *)(&local_160);
  do {
    iVar3 = piVar26[3];
    piVar2 = (int *)(piVar26 + 8);
    lVar21 = (long)iVar3;
    iVar4 = piVar26[5];
    iVar5 = piVar26[7];
    lVar11 = (long)piVar26[1];
    iVar6 = piVar26[2];
    lVar13 = (long)iVar4;
    lVar22 = (long)iVar5;
    iVar7 = piVar26[6];
    iVar8 = piVar26[4];
    lVar24 = (lVar11 + lVar21) * 0x1c6a;
    lVar20 = (long)iVar8;
    lVar14 = (long)iVar6 + (long)iVar7;
    lVar18 = lVar14 - lVar20;
    lVar15 = (lVar11 + lVar13) * 0x1574;
    lVar9 = (lVar11 + lVar21 + lVar13 + lVar22) * 0xcc0;
    lVar12 = ((long)*piVar26 + 0x4010) * 0x2000 + lVar18 * 0x2b6c;
    lVar19 = (lVar20 - iVar7) * 0x517e;
    lVar16 = lVar9 + (lVar11 + lVar22) * 3000;
    lVar23 = lVar24 + lVar15 + lVar16 + (long)piVar26[1] * -0x1d8a;
    lVar11 = lVar12 + (long)iVar7 * 0x43b5 + lVar19;
    lVar17 = (lVar20 - iVar6) * 0xdc9;
    lVar13 = lVar9 + (lVar21 + lVar13) * -0x2537;
    lVar20 = *param_4;
    lVar21 = (lVar21 + lVar22) * -0x398b;
    *(undefined1 *)(lVar20 + (ulong)param_5) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar11 + lVar23) >> 0x12 & 0x3ff));
    lVar22 = lVar19 + lVar17 + lVar12 + (long)iVar8 * -0x3a4c;
    lVar20 = lVar20 + (ulong)param_5;
    lVar19 = lVar13 + (long)iVar3 * 0x4258 + lVar24 + lVar21;
    *(undefined1 *)(lVar20 + 10) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar11 - lVar23) >> 0x12 & 0x3ff));
    lVar14 = lVar12 + lVar14 * -0x24fb;
    *(undefined1 *)(lVar20 + 1) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar22 + lVar19) >> 0x12 & 0x3ff));
    lVar15 = lVar13 + (long)iVar4 * -0x2626 + lVar15;
    lVar11 = lVar14 + (long)iVar7 * -0x193d;
    *(undefined1 *)(lVar20 + 9) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar22 - lVar19) >> 0x12 & 0x3ff));
    lVar17 = lVar12 + (long)iVar6 * -0x306f + lVar17;
    *(undefined1 *)(lVar20 + 2) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar11 + lVar15) >> 0x12 & 0x3ff));
    lVar16 = lVar21 + (long)iVar5 * 0x4347 + lVar16;
    *(undefined1 *)(lVar20 + 8) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar11 - lVar15) >> 0x12 & 0x3ff));
    lVar14 = (long)iVar6 * -0x2c83 + (long)iVar8 * 0x3e39 + lVar14;
    *(undefined1 *)(lVar20 + 3) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar17 + lVar16) >> 0x12 & 0x3ff));
    lVar9 = (long)iVar4 * 0x200b + (long)iVar3 * -0x2ef3 + (long)iVar5 * -0x35ea + lVar9;
    *(undefined1 *)(lVar20 + 7) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar17 - lVar16) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 4) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar14 + lVar9) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 6) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar14 - lVar9) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar20 + 5) =
         *(undefined1 *)(lVar27 + ((ulong)(lVar12 + lVar18 * -0x58ad) >> 0x12 & 0x3ff));
    param_4 = param_4 + 1;
    piVar26 = (int *)(piVar2);
  } while (piVar2 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_11x11(0x8af5b8UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_11x11));
