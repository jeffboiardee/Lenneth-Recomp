#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_3x6 @ 0x9b4910

void jpeg_idct_3x6(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  long lVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  short sVar12;
  short sVar13;
  short sVar14;
  short sVar15;
  short sVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  long lVar26;
  long lVar27;
  long lVar28;
  long lVar29;
  int *piVar30;
  long lVar31;
  int iVar32;
  long lVar33;
  long lVar34;
  long lVar35;
  int iVar36;
  int iVar37;
  long lVar38;
  long lVar39;
  long lVar40;
  long lVar41;
  long lVar42;
  
  param_5 = param_5 & 0xffffffff;
  piVar30 = (int *)(*(int **)(param_2 + 0x58));
  sVar12 = param_3[0x10];
  iVar9 = piVar30[0x10];
  lVar29 = *(long *)(param_1 + 0x1b8) + -0x180;
  sVar13 = param_3[0x21];
  iVar36 = piVar30[0x21];
  sVar14 = param_3[0x11];
  iVar10 = piVar30[0x11];
  iVar11 = piVar30[0x12];
  iVar32 = piVar30[0x22];
  sVar15 = param_3[0x22];
  sVar16 = param_3[0x12];
  iVar17 = (int)param_3[0x2a] * piVar30[0x2a];
  iVar18 = (int)param_3[0x1a] * piVar30[0x1a];
  iVar19 = (int)param_3[0x18] * piVar30[0x18];
  iVar20 = (int)param_3[0x28] * piVar30[0x28];
  iVar21 = (int)param_3[0x19] * piVar30[0x19];
  iVar22 = (int)param_3[8] * piVar30[8];
  iVar23 = (int)param_3[10] * piVar30[10];
  iVar24 = (int)param_3[9] * piVar30[9];
  lVar1 = (-(ulong)((uint)((int)*param_3 * *piVar30) >> 0x1f) & 0xffffe00000000000 |
          (ulong)(uint)((int)*param_3 * *piVar30) << 0xd) + 0x400;
  iVar25 = (int)param_3[0x29] * piVar30[0x29];
  lVar26 = ((long)iVar22 + (long)iVar20) * 0xbb6;
  lVar38 = ((long)iVar23 + (long)iVar17) * 0xbb6;
  lVar39 = lVar1 + (long)((int)param_3[0x20] * piVar30[0x20]) * 0x16a1;
  lVar33 = (-(ulong)((uint)((int)param_3[2] * piVar30[2]) >> 0x1f) & 0xffffe00000000000 |
           (ulong)(uint)((int)param_3[2] * piVar30[2]) << 0xd) + 0x400;
  lVar34 = ((long)iVar24 + (long)iVar25) * 0xbb6;
  lVar31 = lVar26 + ((long)iVar22 + (long)iVar19) * 0x2000;
  lVar2 = (-(ulong)((uint)((int)param_3[1] * piVar30[1]) >> 0x1f) & 0xffffe00000000000 |
          (ulong)(uint)((int)param_3[1] * piVar30[1]) << 0xd) + 0x400;
  lVar40 = lVar33 + (long)(sVar15 * iVar32) * 0x16a1;
  lVar3 = lVar39 + (long)(sVar12 * iVar9) * 0x2731;
  lVar4 = lVar40 + (long)(sVar16 * iVar11) * 0x2731;
  lVar5 = lVar38 + ((long)iVar23 + (long)iVar18) * 0x2000;
  lVar42 = lVar2 + (long)(sVar13 * iVar36) * 0x16a1;
  lVar6 = lVar34 + ((long)iVar24 + (long)iVar21) * 0x2000;
  lVar7 = lVar42 + (long)(sVar14 * iVar10) * 0x2731;
  lVar28 = (long)(int)(lVar4 + lVar5 >> 0xb);
  lVar35 = (long)(int)(lVar7 + lVar6 >> 0xb);
  lVar27 = (((lVar3 + lVar31) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar41 = *param_4;
  lVar8 = lVar27 + lVar28 * 0x16a1;
  iVar22 = (iVar22 - iVar19) - iVar20;
  iVar37 = (int)(lVar1 + (long)((int)param_3[0x20] * piVar30[0x20]) * -0x2d42 >> 0xb);
  *(undefined1 *)(lVar41 + param_5) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar8 + lVar35 * 0x2731) >> 0x12 & 0x3ff));
  lVar41 = lVar41 + param_5;
  iVar23 = (iVar23 - iVar18) - iVar17;
  iVar24 = (iVar24 - iVar21) - iVar25;
  *(undefined1 *)(lVar41 + 2) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar8 + lVar35 * -0x2731) >> 0x12 & 0x3ff));
  iVar32 = (int)(lVar33 + (long)(sVar15 * iVar32) * -0x2d42 >> 0xb);
  iVar36 = (int)(lVar2 + (long)(sVar13 * iVar36) * -0x2d42 >> 0xb);
  lVar2 = (long)(iVar23 * 4 + iVar32);
  *(undefined1 *)(lVar41 + 1) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar27 + lVar28 * -0x2d42) >> 0x12 & 0x3ff));
  lVar8 = (long)(iVar24 * 4 + iVar36);
  lVar35 = ((long)(iVar22 * 4 + iVar37) + 0x4010) * 0x2000;
  lVar1 = lVar35 + lVar2 * 0x16a1;
  lVar33 = param_4[1];
  lVar39 = lVar39 + (long)(sVar12 * iVar9) * -0x2731;
  lVar26 = lVar26 + ((long)iVar20 - (long)iVar19) * 0x2000;
  lVar40 = lVar40 + (long)(sVar16 * iVar11) * -0x2731;
  lVar38 = lVar38 + ((long)iVar17 - (long)iVar18) * 0x2000;
  *(undefined1 *)(lVar33 + param_5) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar8 * 0x2731) >> 0x12 & 0x3ff));
  lVar42 = lVar42 + (long)(sVar14 * iVar10) * -0x2731;
  lVar34 = lVar34 + ((long)iVar25 - (long)iVar21) * 0x2000;
  lVar33 = lVar33 + param_5;
  *(undefined1 *)(lVar33 + 2) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar8 * -0x2731) >> 0x12 & 0x3ff));
  lVar8 = (long)(int)(lVar40 + lVar38 >> 0xb);
  lVar28 = (((lVar39 + lVar26) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar41 = (long)(int)(lVar42 + lVar34 >> 0xb);
  lVar1 = lVar28 + lVar8 * 0x16a1;
  *(undefined1 *)(lVar33 + 1) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar35 + lVar2 * -0x2d42) >> 0x12 & 0x3ff));
  lVar33 = param_4[2] + param_5;
  *(undefined1 *)(param_4[2] + param_5) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar41 * 0x2731) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar33 + 2) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar41 * -0x2731) >> 0x12 & 0x3ff));
  lVar2 = (long)(int)(lVar40 - lVar38 >> 0xb);
  lVar41 = (((lVar39 - lVar26) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar39 = (long)(int)(lVar42 - lVar34 >> 0xb);
  lVar1 = lVar41 + lVar2 * 0x16a1;
  *(undefined1 *)(lVar33 + 1) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar28 + lVar8 * -0x2d42) >> 0x12 & 0x3ff));
  lVar33 = param_4[3] + param_5;
  *(undefined1 *)(param_4[3] + param_5) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar39 * 0x2731) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar33 + 2) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar39 * -0x2731) >> 0x12 & 0x3ff));
  lVar42 = ((long)(iVar37 + iVar22 * -4) + 0x4010) * 0x2000;
  lVar39 = (long)(iVar32 + iVar23 * -4);
  lVar40 = (long)(iVar36 + iVar24 * -4);
  lVar1 = lVar42 + lVar39 * 0x16a1;
  *(undefined1 *)(lVar33 + 1) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar41 + lVar2 * -0x2d42) >> 0x12 & 0x3ff));
  lVar33 = param_4[4] + param_5;
  *(undefined1 *)(param_4[4] + param_5) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar40 * 0x2731) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar33 + 2) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar40 * -0x2731) >> 0x12 & 0x3ff));
  lVar2 = (long)(int)(lVar4 - lVar5 >> 0xb);
  lVar40 = (long)(int)(lVar7 - lVar6 >> 0xb);
  lVar31 = (((lVar3 - lVar31) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar1 = lVar31 + lVar2 * 0x16a1;
  *(undefined1 *)(lVar33 + 1) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar42 + lVar39 * -0x2d42) >> 0x12 & 0x3ff));
  lVar33 = param_4[5] + param_5;
  *(undefined1 *)(param_4[5] + param_5) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar40 * 0x2731) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar33 + 2) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar1 + lVar40 * -0x2731) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar33 + 1) =
       *(undefined1 *)(lVar29 + ((ulong)(lVar31 + lVar2 * -0x2d42) >> 0x12 & 0x3ff));
  return;
}


static lift_fn_register lift_reg_jpeg_idct_3x6(0x8b4910UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_3x6));
