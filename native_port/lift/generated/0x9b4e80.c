#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_2x4 @ 0x9b4e80

void jpeg_idct_2x4(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  long lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  long lVar8;
  int *piVar9;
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
  
  param_5 = param_5 & 0xffffffff;
  piVar9 = (int *)(*(int **)(param_2 + 0x58));
  iVar2 = piVar9[0x19];
  lVar12 = *(long *)(param_1 + 0x1b8) + -0x180;
  sVar5 = param_3[0x19];
  sVar6 = param_3[1];
  iVar3 = piVar9[1];
  iVar4 = piVar9[0x11];
  sVar7 = param_3[0x11];
  lVar21 = *param_4;
  lVar20 = ((long)((int)param_3[0x18] * piVar9[0x18]) + (long)((int)param_3[8] * piVar9[8])) *
           0x1151;
  lVar13 = ((long)(sVar5 * iVar2) + (long)((int)param_3[9] * piVar9[9])) * 0x1151;
  lVar18 = lVar20 + (long)((int)param_3[8] * piVar9[8]) * 0x187e;
  lVar19 = ((long)((int)*param_3 * *piVar9) + (long)((int)param_3[0x10] * piVar9[0x10])) * 0x2000;
  lVar17 = lVar13 + (long)((int)param_3[9] * piVar9[9]) * 0x187e;
  lVar16 = ((long)(sVar6 * iVar3) + (long)(sVar7 * iVar4)) * 0x2000;
  lVar11 = lVar19 + lVar18 + 0x2008000;
  lVar15 = lVar16 + lVar17;
  lVar20 = lVar20 + (long)((int)param_3[0x18] * piVar9[0x18]) * -0x3b21;
  lVar10 = ((long)((int)*param_3 * *piVar9) - (long)((int)param_3[0x10] * piVar9[0x10])) * 0x2000;
  *(undefined1 *)(lVar21 + param_5) =
       *(undefined1 *)(lVar12 + ((ulong)(lVar11 + lVar15) >> 0x10 & 0x3ff));
  lVar13 = lVar13 + (long)(sVar5 * iVar2) * -0x3b21;
  lVar8 = ((long)(sVar6 * iVar3) - (long)(sVar7 * iVar4)) * 0x2000;
  lVar14 = lVar8 + lVar13;
  lVar1 = lVar10 + lVar20 + 0x2008000;
  *(undefined1 *)(lVar21 + param_5 + 1) =
       *(undefined1 *)(lVar12 + ((ulong)(lVar11 - lVar15) >> 0x10 & 0x3ff));
  lVar15 = param_4[1];
  lVar8 = lVar8 - lVar13;
  *(undefined1 *)(lVar15 + param_5) =
       *(undefined1 *)(lVar12 + ((ulong)(lVar1 + lVar14) >> 0x10 & 0x3ff));
  lVar11 = (lVar10 - lVar20) + 0x2008000;
  *(undefined1 *)(lVar15 + param_5 + 1) =
       *(undefined1 *)(lVar12 + ((ulong)(lVar1 - lVar14) >> 0x10 & 0x3ff));
  lVar16 = lVar16 - lVar17;
  lVar14 = param_4[2];
  lVar15 = (lVar19 - lVar18) + 0x2008000;
  *(undefined1 *)(lVar14 + param_5) =
       *(undefined1 *)(lVar12 + ((ulong)(lVar11 + lVar8) >> 0x10 & 0x3ff));
  *(undefined1 *)(lVar14 + param_5 + 1) =
       *(undefined1 *)(lVar12 + ((ulong)(lVar11 - lVar8) >> 0x10 & 0x3ff));
  lVar11 = param_4[3];
  *(undefined1 *)(lVar11 + param_5) =
       *(undefined1 *)(lVar12 + ((ulong)(lVar15 + lVar16) >> 0x10 & 0x3ff));
  *(undefined1 *)(lVar11 + param_5 + 1) =
       *(undefined1 *)(lVar12 + ((ulong)(lVar15 - lVar16) >> 0x10 & 0x3ff));
  return;
}


static lift_fn_register lift_reg_jpeg_idct_2x4(0x8b4e80UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_2x4));
