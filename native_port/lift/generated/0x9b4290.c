#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_5x10 @ 0x9b4290

void jpeg_idct_5x10(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  int iVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  short *psVar9;
  long lVar10;
  int iVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  int *piVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  int *piVar20;
  undefined1 uStack0000000000000000;
  int local_c8 [5];
  int local_b4 [5];
  int local_a0 [5];
  int local_8c [5];
  int local_78 [5];
  int local_64 [5];
  int local_50 [5];
  int local_3c [5];
  int local_28 [5];
  int local_14 [5];
  
  lVar19 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar9 = (short *)(param_3);
  piVar16 = (int *)(local_c8);
  piVar20 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar9 + 1);
    lVar3 = (long)((int)(intptr_t)psVar9[0x18] * piVar20[0x18]) + (long)((int)(intptr_t)psVar9[0x38] * piVar20[0x38]);
    lVar12 = (long)((int)(intptr_t)psVar9[0x18] * piVar20[0x18]) - (long)((int)(intptr_t)psVar9[0x38] * piVar20[0x38]);
    iVar5 = (int)(intptr_t)psVar9[8] * piVar20[8];
    iVar11 = (int)(intptr_t)psVar9[0x20] * piVar20[0x20];
    lVar18 = (long)((int)(intptr_t)psVar9[0x28] * piVar20[0x28]) * 0x2000;
    lVar13 = ((long)((int)(intptr_t)psVar9[0x30] * piVar20[0x30]) + (long)((int)(intptr_t)psVar9[0x10] * piVar20[0x10]))
             * 0x1a9a;
    lVar14 = lVar13 + (long)((int)(intptr_t)psVar9[0x10] * piVar20[0x10]) * 0x1071;
    lVar13 = lVar13 + (long)((int)(intptr_t)psVar9[0x30] * piVar20[0x30]) * -0x45a4;
    lVar17 = lVar18 + lVar12 * -0x19e3;
    lVar2 = (-(ulong)((uint)((int)*psVar9 * *piVar20) >> 0x1f) & 0xffffe00000000000 |
            (ulong)(uint)((int)*psVar9 * *piVar20) << 0xd) + 0x400;
    lVar7 = lVar2 + (long)iVar11 * 0x249d;
    lVar18 = lVar18 + lVar12 * 0x9e3;
    lVar6 = lVar2 + (long)iVar11 * -0xdfc;
    lVar4 = lVar3 * 0x1e6f + (long)iVar5 * 0x2cb3 + lVar18;
    lVar15 = lVar17 + lVar3 * -0x12cf + (long)iVar5 * 0x148c;
    lVar8 = lVar7 + lVar14;
    lVar10 = lVar6 + lVar13;
    lVar17 = ((long)iVar5 * 0x2853 + lVar3 * -0x12cf) - lVar17;
    lVar7 = lVar7 - lVar14;
    lVar6 = lVar6 - lVar13;
    lVar18 = (long)iVar5 * 0x714 + lVar3 * -0x1e6f + lVar18;
    iVar5 = (iVar5 - (int)lVar12) - (int)(intptr_t)psVar9[0x28] * piVar20[0x28];
    *piVar16 = (int)(lVar8 + lVar4 >> 0xb);
    iVar11 = (int)(lVar2 + ((long)iVar11 * 0x249d + (long)iVar11 * -0xdfc) * -2 >> 0xb);
    piVar16[5] = (int)(lVar10 + lVar17 >> 0xb);
    piVar16[0x2d] = (int)(lVar8 - lVar4 >> 0xb);
    piVar16[0x28] = (int)(lVar10 - lVar17 >> 0xb);
    piVar16[10] = iVar5 * 4 + iVar11;
    piVar16[0x23] = iVar11 + iVar5 * -4;
    piVar16[0xf] = (int)(lVar6 + lVar15 >> 0xb);
    piVar16[0x1e] = (int)(lVar6 - lVar15 >> 0xb);
    piVar16[0x14] = (int)(lVar7 + lVar18 >> 0xb);
    piVar16[0x19] = (int)(lVar7 - lVar18 >> 0xb);
    psVar9 = (short *)(psVar1);
    piVar16 = (int *)(piVar16 + 1);
    piVar20 = (int *)(piVar20 + 1);
  } while (psVar1 != param_3 + 5);
  piVar16 = (int *)(local_c8);
  do {
    piVar20 = (int *)(piVar16 + 5);
    lVar2 = *param_4 + (ulong)param_5;
    lVar8 = (long)piVar16[2] - (long)piVar16[4];
    lVar3 = (long)piVar16[2] + (long)piVar16[4];
    lVar10 = ((long)*piVar16 + 0x4010) * 0x2000;
    lVar18 = ((long)piVar16[3] + (long)piVar16[1]) * 0x1a9a;
    lVar7 = lVar10 + lVar8 * 0xb50;
    lVar6 = lVar18 + (long)piVar16[1] * 0x1071;
    lVar4 = lVar7 + lVar3 * 0x194c;
    lVar7 = lVar7 + lVar3 * -0x194c;
    lVar18 = lVar18 + (long)piVar16[3] * -0x45a4;
    *(undefined1 *)(*param_4 + (ulong)param_5) =
         *(undefined1 *)(lVar19 + ((ulong)(lVar4 + lVar6) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar2 + 4) = *(undefined1 *)(lVar19 + ((ulong)(lVar4 - lVar6) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar2 + 1) = *(undefined1 *)(lVar19 + ((ulong)(lVar7 + lVar18) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar2 + 3) = *(undefined1 *)(lVar19 + ((ulong)(lVar7 - lVar18) >> 0x12 & 0x3ff))
    ;
    *(undefined1 *)(lVar2 + 2) =
         *(undefined1 *)(lVar19 + ((ulong)(lVar10 + lVar8 * -0x2d40) >> 0x12 & 0x3ff));
    piVar16 = (int *)(piVar20);
    param_4 = param_4 + 1;
  } while (piVar20 != (int *)&uStack0000000000000000);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_5x10(0x8b4290UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_5x10));
