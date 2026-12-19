#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_4x4 @ 0x9ae5d4

void jpeg_idct_4x4(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  short sVar12;
  short sVar13;
  short sVar14;
  int iVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  long lVar23;
  int iVar24;
  long lVar25;
  int iVar26;
  long lVar27;
  int iVar28;
  int iVar29;
  int iVar30;
  int iVar31;
  int iVar32;
  int iVar33;
  int iVar34;
  long lVar35;
  long lVar36;
  long lVar37;
  int iVar38;
  long lVar39;
  long lVar40;
  int *piVar41;
  int local_70;
  
  param_5 = param_5 & 0xffffffff;
  piVar41 = (int *)(*(int **)(param_2 + 0x58));
  sVar6 = param_3[0x10];
  iVar15 = *piVar41;
  sVar7 = *param_3;
  lVar16 = *(long *)(param_1 + 0x1b8) + -0x180;
  iVar19 = piVar41[0x10];
  sVar8 = param_3[0x18];
  iVar24 = piVar41[1];
  sVar9 = param_3[0x11];
  sVar10 = param_3[0x19];
  iVar33 = piVar41[0x18];
  sVar11 = param_3[1];
  iVar20 = piVar41[0x11];
  iVar34 = piVar41[0x19];
  sVar12 = param_3[2];
  iVar3 = piVar41[2];
  sVar13 = param_3[0x12];
  iVar4 = piVar41[0x12];
  iVar5 = piVar41[0x1a];
  sVar14 = param_3[0x1a];
  lVar18 = ((long)((int)param_3[0x1b] * piVar41[0x1b]) + (long)((int)param_3[0xb] * piVar41[0xb])) *
           0x1151 + 0x400;
  lVar25 = ((long)(sVar10 * iVar34) + (long)((int)param_3[9] * piVar41[9])) * 0x1151 + 0x400;
  iVar38 = ((int)param_3[3] * piVar41[3] + (int)param_3[0x13] * piVar41[0x13]) * 4;
  lVar39 = ((long)(sVar14 * iVar5) + (long)((int)param_3[10] * piVar41[10])) * 0x1151 + 0x400;
  lVar27 = ((long)(sVar8 * iVar33) + (long)((int)param_3[8] * piVar41[8])) * 0x1151 + 0x400;
  iVar31 = (sVar7 * iVar15 + sVar6 * iVar19) * 4;
  iVar21 = (int)(lVar18 + (long)((int)param_3[0xb] * piVar41[0xb]) * 0x187e >> 0xb);
  iVar1 = iVar21 + iVar38;
  iVar28 = (sVar11 * iVar24 + sVar9 * iVar20) * 4;
  local_70 = (int)(lVar27 + (long)((int)param_3[8] * piVar41[8]) * 0x187e >> 0xb);
  iVar29 = (int)(lVar25 + (long)((int)param_3[9] * piVar41[9]) * 0x187e >> 0xb);
  iVar2 = iVar29 + iVar28;
  iVar30 = (sVar12 * iVar3 + sVar13 * iVar4) * 4;
  iVar32 = (int)(lVar39 + (long)((int)param_3[10] * piVar41[10]) * 0x187e >> 0xb);
  lVar37 = ((long)iVar1 + (long)iVar2) * 0x1151;
  lVar17 = (long)(iVar32 + iVar30);
  lVar36 = (long)(local_70 + iVar31) + 0x4010;
  lVar23 = lVar37 + (long)iVar2 * 0x187e;
  lVar35 = (lVar36 + lVar17) * 0x2000;
  lVar40 = *param_4;
  lVar37 = lVar37 + (long)iVar1 * -0x3b21;
  iVar26 = ((int)param_3[3] * piVar41[3] - (int)param_3[0x13] * piVar41[0x13]) * 4;
  lVar17 = (lVar36 - lVar17) * 0x2000;
  iVar22 = (int)(lVar18 + (long)((int)param_3[0x1b] * piVar41[0x1b]) * -0x3b21 >> 0xb);
  iVar1 = iVar22 + iVar26;
  *(undefined1 *)(lVar40 + param_5) =
       *(undefined1 *)(lVar16 + ((ulong)(lVar35 + lVar23) >> 0x12 & 0x3ff));
  iVar24 = (sVar11 * iVar24 - sVar9 * iVar20) * 4;
  lVar40 = lVar40 + param_5;
  iVar20 = (int)(lVar25 + (long)(sVar10 * iVar34) * -0x3b21 >> 0xb);
  iVar2 = iVar20 + iVar24;
  iVar34 = (sVar7 * iVar15 - sVar6 * iVar19) * 4;
  iVar15 = (int)(lVar27 + (long)(sVar8 * iVar33) * -0x3b21 >> 0xb);
  *(undefined1 *)(lVar40 + 3) = *(undefined1 *)(lVar16 + ((ulong)(lVar35 - lVar23) >> 0x12 & 0x3ff))
  ;
  iVar33 = (sVar12 * iVar3 - sVar13 * iVar4) * 4;
  iVar19 = (int)(lVar39 + (long)(sVar14 * iVar5) * -0x3b21 >> 0xb);
  lVar39 = ((long)iVar1 + (long)iVar2) * 0x1151;
  *(undefined1 *)(lVar40 + 1) = *(undefined1 *)(lVar16 + ((ulong)(lVar17 + lVar37) >> 0x12 & 0x3ff))
  ;
  lVar36 = (long)(iVar19 + iVar33);
  lVar18 = (long)(iVar15 + iVar34) + 0x4010;
  lVar23 = lVar39 + (long)iVar2 * 0x187e;
  iVar26 = iVar26 - iVar22;
  lVar27 = (lVar18 + lVar36) * 0x2000;
  *(undefined1 *)(lVar40 + 2) = *(undefined1 *)(lVar16 + ((ulong)(lVar17 - lVar37) >> 0x12 & 0x3ff))
  ;
  lVar39 = lVar39 + (long)iVar1 * -0x3b21;
  lVar25 = param_4[1] + param_5;
  *(undefined1 *)(param_4[1] + param_5) =
       *(undefined1 *)(lVar16 + ((ulong)(lVar27 + lVar23) >> 0x12 & 0x3ff));
  lVar17 = (lVar18 - lVar36) * 0x2000;
  iVar24 = iVar24 - iVar20;
  *(undefined1 *)(lVar25 + 3) = *(undefined1 *)(lVar16 + ((ulong)(lVar27 - lVar23) >> 0x12 & 0x3ff))
  ;
  lVar27 = ((long)iVar26 + (long)iVar24) * 0x1151;
  *(undefined1 *)(lVar25 + 1) = *(undefined1 *)(lVar16 + ((ulong)(lVar17 + lVar39) >> 0x12 & 0x3ff))
  ;
  lVar18 = (long)(iVar34 - iVar15) + 0x4010;
  lVar40 = (long)(iVar33 - iVar19);
  lVar36 = lVar27 + (long)iVar24 * 0x187e;
  lVar37 = (lVar18 + lVar40) * 0x2000;
  *(undefined1 *)(lVar25 + 2) = *(undefined1 *)(lVar16 + ((ulong)(lVar17 - lVar39) >> 0x12 & 0x3ff))
  ;
  lVar25 = param_4[2];
  iVar38 = iVar38 - iVar21;
  *(undefined1 *)(lVar25 + param_5) =
       *(undefined1 *)(lVar16 + ((ulong)(lVar37 + lVar36) >> 0x12 & 0x3ff));
  lVar40 = (lVar18 - lVar40) * 0x2000;
  lVar27 = lVar27 + (long)iVar26 * -0x3b21;
  lVar25 = lVar25 + param_5;
  iVar28 = iVar28 - iVar29;
  *(undefined1 *)(lVar25 + 3) = *(undefined1 *)(lVar16 + ((ulong)(lVar37 - lVar36) >> 0x12 & 0x3ff))
  ;
  lVar39 = ((long)iVar38 + (long)iVar28) * 0x1151;
  *(undefined1 *)(lVar25 + 1) = *(undefined1 *)(lVar16 + ((ulong)(lVar40 + lVar27) >> 0x12 & 0x3ff))
  ;
  lVar37 = (long)(iVar30 - iVar32);
  lVar18 = (long)(iVar31 - local_70) + 0x4010;
  lVar17 = lVar39 + (long)iVar28 * 0x187e;
  lVar36 = (lVar18 + lVar37) * 0x2000;
  *(undefined1 *)(lVar25 + 2) = *(undefined1 *)(lVar16 + ((ulong)(lVar40 - lVar27) >> 0x12 & 0x3ff))
  ;
  lVar39 = lVar39 + (long)iVar38 * -0x3b21;
  lVar25 = param_4[3] + param_5;
  *(undefined1 *)(param_4[3] + param_5) =
       *(undefined1 *)(lVar16 + ((ulong)(lVar36 + lVar17) >> 0x12 & 0x3ff));
  lVar18 = (lVar18 - lVar37) * 0x2000;
  *(undefined1 *)(lVar25 + 3) = *(undefined1 *)(lVar16 + ((ulong)(lVar36 - lVar17) >> 0x12 & 0x3ff))
  ;
  *(undefined1 *)(lVar25 + 1) = *(undefined1 *)(lVar16 + ((ulong)(lVar18 + lVar39) >> 0x12 & 0x3ff))
  ;
  *(undefined1 *)(lVar25 + 2) = *(undefined1 *)(lVar16 + ((ulong)(lVar18 - lVar39) >> 0x12 & 0x3ff))
  ;
  return;
}


static lift_fn_register lift_reg_jpeg_idct_4x4(0x8ae5d4UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_4x4));
