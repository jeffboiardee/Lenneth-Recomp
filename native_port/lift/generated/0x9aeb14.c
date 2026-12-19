#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_3x3 @ 0x9aeb14

void jpeg_idct_3x3(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  long lVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  short sVar13;
  short sVar14;
  short sVar15;
  short sVar16;
  short sVar17;
  short sVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  int *piVar23;
  long lVar24;
  long lVar25;
  
  param_5 = param_5 & 0xffffffff;
  piVar23 = (int *)(*(int **)(param_2 + 0x58));
  sVar13 = param_3[0x10];
  sVar14 = param_3[0x12];
  iVar7 = piVar23[0x10];
  iVar8 = piVar23[0x12];
  sVar15 = param_3[8];
  iVar9 = piVar23[0x11];
  iVar10 = piVar23[10];
  iVar11 = piVar23[8];
  sVar16 = param_3[0x11];
  sVar17 = param_3[10];
  iVar12 = piVar23[9];
  sVar18 = param_3[9];
  lVar24 = *(long *)(param_1 + 0x1b8) + -0x180;
  lVar1 = (ulong)(uint)((int)*param_3 * *piVar23) * 0x2000 + 0x400;
  lVar25 = (-(ulong)((uint)((int)param_3[2] * piVar23[2]) >> 0x1f) & 0xffffe00000000000 |
           (ulong)(uint)((int)param_3[2] * piVar23[2]) << 0xd) + 0x400;
  lVar22 = lVar1 + (long)(sVar13 * iVar7) * 0x16a1;
  lVar2 = (-(ulong)((uint)((int)param_3[1] * piVar23[1]) >> 0x1f) & 0xffffe00000000000 |
          (ulong)(uint)((int)param_3[1] * piVar23[1]) << 0xd) + 0x400;
  lVar3 = lVar25 + (long)(sVar14 * iVar8) * 0x16a1;
  lVar4 = lVar2 + (long)(sVar16 * iVar9) * 0x16a1;
  lVar19 = (long)(int)(lVar3 + (long)(sVar17 * iVar10) * 0x2731 >> 0xb);
  lVar21 = (long)(int)(lVar4 + (long)(sVar18 * iVar12) * 0x2731 >> 0xb);
  lVar20 = (((lVar22 + (long)(sVar15 * iVar11) * 0x2731) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar5 = lVar20 + lVar19 * 0x16a1;
  lVar6 = *param_4 + param_5;
  *(undefined1 *)(*param_4 + param_5) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar5 + lVar21 * 0x2731) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar6 + 2) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar5 + lVar21 * -0x2731) >> 0x12 & 0x3ff));
  lVar21 = (((lVar1 + (long)(sVar13 * iVar7) * -0x2d42) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar5 = (long)(int)(lVar25 + (long)(sVar14 * iVar8) * -0x2d42 >> 0xb);
  lVar2 = (long)(int)(lVar2 + (long)(sVar16 * iVar9) * -0x2d42 >> 0xb);
  lVar1 = lVar21 + lVar5 * 0x16a1;
  *(undefined1 *)(lVar6 + 1) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar20 + lVar19 * -0x2d42) >> 0x12 & 0x3ff));
  lVar25 = param_4[1];
  *(undefined1 *)(lVar25 + param_5) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar1 + lVar2 * 0x2731) >> 0x12 & 0x3ff));
  lVar25 = lVar25 + param_5;
  *(undefined1 *)(lVar25 + 2) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar1 + lVar2 * -0x2731) >> 0x12 & 0x3ff));
  lVar2 = (long)(int)(lVar3 + (long)(sVar17 * iVar10) * -0x2731 >> 0xb);
  lVar3 = (long)(int)(lVar4 + (long)(sVar18 * iVar12) * -0x2731 >> 0xb);
  lVar22 = (((lVar22 + (long)(sVar15 * iVar11) * -0x2731) * 0x200000 >> 0x20) + 0x4010) * 0x2000;
  lVar1 = lVar22 + lVar2 * 0x16a1;
  *(undefined1 *)(lVar25 + 1) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar21 + lVar5 * -0x2d42) >> 0x12 & 0x3ff));
  lVar25 = param_4[2] + param_5;
  *(undefined1 *)(param_4[2] + param_5) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar1 + lVar3 * 0x2731) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar25 + 2) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar1 + lVar3 * -0x2731) >> 0x12 & 0x3ff));
  *(undefined1 *)(lVar25 + 1) =
       *(undefined1 *)(lVar24 + ((ulong)(lVar22 + lVar2 * -0x2d42) >> 0x12 & 0x3ff));
  return;
}


static lift_fn_register lift_reg_jpeg_idct_3x3(0x8aeb14UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_3x3));
