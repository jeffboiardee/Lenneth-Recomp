#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_4x2 @ 0x9b3390

void jpeg_idct_4x2(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  long lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  long lVar10;
  int *piVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  
  param_5 = param_5 & 0xffffffff;
  piVar11 = (int *)(*(int **)(param_2 + 0x58));
  lVar14 = *(long *)(param_1 + 0x1b8) + -0x180;
  sVar6 = *param_3;
  sVar7 = param_3[8];
  iVar2 = *piVar11;
  iVar3 = piVar11[8];
  iVar4 = piVar11[2];
  lVar10 = (long)((int)param_3[3] * piVar11[3]) + (long)((int)param_3[0xb] * piVar11[0xb]);
  iVar5 = piVar11[10];
  lVar13 = (long)((int)param_3[1] * piVar11[1]) + (long)((int)param_3[9] * piVar11[9]);
  sVar8 = param_3[2];
  sVar9 = param_3[10];
  lVar16 = (lVar13 + lVar10) * 0x1151;
  lVar12 = (long)(sVar8 * iVar4) + (long)(sVar9 * iVar5);
  lVar1 = (long)(sVar6 * iVar2) + (long)(sVar7 * iVar3) + 0x1004;
  lVar15 = lVar16 + lVar13 * 0x187e;
  lVar19 = (long)((int)param_3[1] * piVar11[1]) - (long)((int)param_3[9] * piVar11[9]);
  lVar13 = (lVar1 + lVar12) * 0x2000;
  lVar18 = (long)((int)param_3[3] * piVar11[3]) - (long)((int)param_3[0xb] * piVar11[0xb]);
  lVar16 = lVar16 + lVar10 * -0x3b21;
  lVar10 = *param_4 + param_5;
  *(undefined1 *)(*param_4 + param_5) =
       *(undefined1 *)(lVar14 + ((ulong)(lVar13 + lVar15) >> 0x10 & 0x3ff));
  lVar12 = (lVar1 - lVar12) * 0x2000;
  *(undefined1 *)(lVar10 + 3) = *(undefined1 *)(lVar14 + ((ulong)(lVar13 - lVar15) >> 0x10 & 0x3ff))
  ;
  lVar13 = (lVar19 + lVar18) * 0x1151;
  *(undefined1 *)(lVar10 + 1) = *(undefined1 *)(lVar14 + ((ulong)(lVar12 + lVar16) >> 0x10 & 0x3ff))
  ;
  lVar1 = ((long)(sVar6 * iVar2) - (long)(sVar7 * iVar3)) + 0x1004;
  lVar17 = (long)(sVar8 * iVar4) - (long)(sVar9 * iVar5);
  lVar19 = lVar13 + lVar19 * 0x187e;
  lVar15 = (lVar1 + lVar17) * 0x2000;
  *(undefined1 *)(lVar10 + 2) = *(undefined1 *)(lVar14 + ((ulong)(lVar12 - lVar16) >> 0x10 & 0x3ff))
  ;
  lVar13 = lVar13 + lVar18 * -0x3b21;
  lVar10 = (lVar1 - lVar17) * 0x2000;
  lVar1 = param_4[1] + param_5;
  *(undefined1 *)(param_4[1] + param_5) =
       *(undefined1 *)(lVar14 + ((ulong)(lVar15 + lVar19) >> 0x10 & 0x3ff));
  *(undefined1 *)(lVar1 + 3) = *(undefined1 *)(lVar14 + ((ulong)(lVar15 - lVar19) >> 0x10 & 0x3ff));
  *(undefined1 *)(lVar1 + 1) = *(undefined1 *)(lVar14 + ((ulong)(lVar10 + lVar13) >> 0x10 & 0x3ff));
  *(undefined1 *)(lVar1 + 2) = *(undefined1 *)(lVar14 + ((ulong)(lVar10 - lVar13) >> 0x10 & 0x3ff));
  return;
}


static lift_fn_register lift_reg_jpeg_idct_4x2(0x8b3390UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_4x2));
