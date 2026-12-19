#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_6x6 @ 0x9adecc

void jpeg_idct_6x6(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  short *psVar1;
  long lVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  short *psVar11;
  long *plVar12;
  long *plVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  int *piVar17;
  undefined4 *puVar18;
  int iVar19;
  long lVar20;
  long lVar21;
  undefined4 local_90 [6];
  int local_78 [6];
  undefined4 local_60 [6];
  undefined4 local_48 [6];
  int local_30 [6];
  undefined4 local_18 [6];
  
  lVar15 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar11 = (short *)(param_3);
  puVar18 = (undefined4 *)(local_90);
  piVar17 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar11 + 1);
    sVar3 = psVar11[0x20];
    iVar4 = (int)(intptr_t)psVar11[0x28] * piVar17[0x28];
    iVar19 = piVar17[0x20];
    iVar5 = (int)(intptr_t)psVar11[8] * piVar17[8];
    iVar6 = (int)(intptr_t)psVar11[0x18] * piVar17[0x18];
    lVar10 = (-(ulong)((uint)((int)*psVar11 * *piVar17) >> 0x1f) & 0xffffe00000000000 |
             (ulong)(uint)((int)*psVar11 * *piVar17) << 0xd) + 0x400;
    lVar21 = ((long)iVar5 + (long)iVar4) * 0xbb6;
    lVar9 = lVar10 + (long)(sVar3 * iVar19) * 0x16a1;
    lVar2 = lVar21 + ((long)iVar5 + (long)iVar6) * 0x2000;
    lVar7 = lVar9 + (long)((int)(intptr_t)psVar11[0x10] * piVar17[0x10]) * 0x2731;
    iVar5 = (iVar5 - iVar6) - iVar4;
    lVar9 = lVar9 + (long)((int)(intptr_t)psVar11[0x10] * piVar17[0x10]) * -0x2731;
    lVar21 = lVar21 + ((long)iVar4 - (long)iVar6) * 0x2000;
    *puVar18 = (int)(lVar7 + lVar2 >> 0xb);
    iVar19 = (int)(lVar10 + (long)(sVar3 * iVar19) * -0x2d42 >> 0xb);
    puVar18[6] = iVar5 * 4 + iVar19;
    puVar18[0x1e] = (int)(lVar7 - lVar2 >> 0xb);
    puVar18[0x18] = iVar19 + iVar5 * -4;
    puVar18[0xc] = (int)(lVar9 + lVar21 >> 0xb);
    puVar18[0x12] = (int)(lVar9 - lVar21 >> 0xb);
    psVar11 = (short *)(psVar1);
    puVar18 = (undefined4 *)(puVar18 + 1);
    piVar17 = (int *)(piVar17 + 1);
  } while (psVar1 != param_3 + 6);
  plVar12 = (long *)(param_4);
  piVar17 = (int *)(local_78);
  do {
    lVar7 = (long)piVar17[-5];
    plVar13 = (long *)(plVar12 + 1);
    lVar14 = (long)piVar17[-1];
    iVar19 = piVar17[-4];
    lVar20 = (long)piVar17[-3];
    lVar16 = ((long)piVar17[-6] + 0x4010) * 0x2000;
    lVar21 = (lVar7 + lVar14) * 0xbb6;
    lVar10 = lVar16 + (long)piVar17[-2] * 0x16a1;
    lVar9 = lVar10 + (long)iVar19 * 0x2731;
    lVar2 = lVar21 + (lVar7 + lVar20) * 0x2000;
    lVar16 = lVar16 + (long)piVar17[-2] * -0x2d42;
    lVar8 = (lVar7 - lVar20) - lVar14;
    lVar7 = *plVar12 + (param_5 & 0xffffffff);
    *(undefined1 *)(*plVar12 + (param_5 & 0xffffffff)) =
         *(undefined1 *)(lVar15 + ((ulong)(lVar9 + lVar2) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar7 + 5) = *(undefined1 *)(lVar15 + ((ulong)(lVar9 - lVar2) >> 0x12 & 0x3ff));
    lVar10 = lVar10 + (long)iVar19 * -0x2731;
    lVar21 = lVar21 + (lVar14 - lVar20) * 0x2000;
    *(undefined1 *)(lVar7 + 1) =
         *(undefined1 *)(lVar15 + ((ulong)(lVar16 + lVar8 * 0x2000) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar7 + 4) =
         *(undefined1 *)(lVar15 + ((ulong)(lVar16 + lVar8 * -0x2000) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar7 + 2) =
         *(undefined1 *)(lVar15 + ((ulong)(lVar10 + lVar21) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar7 + 3) =
         *(undefined1 *)(lVar15 + ((ulong)(lVar10 - lVar21) >> 0x12 & 0x3ff));
    plVar12 = (long *)(plVar13);
    piVar17 = (int *)(piVar17 + 6);
  } while (plVar13 != param_4 + 6);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_6x6(0x8adeccUL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_6x6));
