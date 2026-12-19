#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_shl(...);
// jpeg_idct_10x5 @ 0x9b24a8

void jpeg_idct_10x5(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)

{
  short *psVar1;
  long lVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  long lVar6;
  short *psVar7;
  long lVar8;
  long *plVar9;
  long *plVar10;
  long lVar11;
  long lVar12;
  int *piVar13;
  long lVar14;
  int *piVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  int local_a0 [16];
  int local_60 [8];
  int local_40 [8];
  int local_20 [8];
  
  lVar23 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar7 = (short *)(param_3);
  piVar13 = (int *)(local_a0);
  piVar15 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar7 + 1);
    lVar20 = (long)((int)(intptr_t)psVar7[0x10] * piVar15[0x10]) - (long)((int)(intptr_t)psVar7[0x20] * piVar15[0x20]);
    lVar11 = (long)((int)(intptr_t)psVar7[0x10] * piVar15[0x10]) + (long)((int)(intptr_t)psVar7[0x20] * piVar15[0x20]);
    lVar2 = (-(ulong)((uint)((int)*psVar7 * *piVar15) >> 0x1f) & 0xffffe00000000000 |
            (ulong)(uint)((int)*psVar7 * *piVar15) << 0xd) + 0x400;
    lVar18 = ((long)((int)(intptr_t)psVar7[0x18] * piVar15[0x18]) + (long)((int)(intptr_t)psVar7[8] * piVar15[8])) *
             0x1a9a;
    lVar6 = lVar2 + lVar20 * 0xb50;
    lVar12 = lVar18 + (long)((int)(intptr_t)psVar7[8] * piVar15[8]) * 0x1071;
    lVar18 = lVar18 + (long)((int)(intptr_t)psVar7[0x18] * piVar15[0x18]) * -0x45a4;
    lVar14 = lVar6 + lVar11 * 0x194c;
    lVar6 = lVar6 + lVar11 * -0x194c;
    *piVar13 = (int)(lVar14 + lVar12 >> 0xb);
    piVar13[0x20] = (int)(lVar14 - lVar12 >> 0xb);
    piVar13[8] = (int)(lVar6 + lVar18 >> 0xb);
    piVar13[0x18] = (int)(lVar6 - lVar18 >> 0xb);
    piVar13[0x10] = (int)(lVar2 + lVar20 * -0x2d40 >> 0xb);
    psVar7 = (short *)(psVar1);
    piVar13 = (int *)(piVar13 + 1);
    piVar15 = (int *)(piVar15 + 1);
  } while (psVar1 != param_3 + 8);
  piVar13 = (int *)(local_a0);
  plVar9 = (long *)(param_4);
  do {
    piVar13 = (int *)(piVar13 + 8);
    iVar3 = piVar13[-7];
    lVar2 = (long)piVar13[-5] + (long)piVar13[-1];
    lVar22 = (long)piVar13[-5] - (long)piVar13[-1];
    lVar8 = ((long)piVar13[-8] + 0x4010) * 0x2000;
    iVar4 = piVar13[-4];
    iVar5 = piVar13[-3];
    lVar21 = (long)iVar5 * 0x2000;
    lVar20 = lVar21 + lVar22 * 0x9e3;
    lVar11 = lVar2 * 0x1e6f + (long)iVar3 * 0x2cb3 + lVar20;
    lVar17 = ((long)piVar13[-2] + (long)piVar13[-6]) * 0x1a9a;
    lVar18 = lVar17 + (long)piVar13[-6] * 0x1071;
    lVar6 = lVar8 + (long)iVar4 * 0x249d;
    lVar24 = (decltype(lVar24))NEON_shl(lVar2 * 0x141,4);
    lVar14 = lVar6 + lVar18;
    lVar17 = lVar17 + (long)piVar13[-2] * -0x45a4;
    plVar10 = (long *)(plVar9 + 1);
    lVar12 = *plVar9;
    lVar21 = lVar21 + lVar22 * -0x19e3;
    lVar6 = lVar6 - lVar18;
    lVar24 = lVar24 + lVar2 * -0x141;
    lVar16 = lVar8 + (long)iVar4 * -0xdfc;
    *(undefined1 *)(lVar12 + (param_5 & 0xffffffff)) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar14 + lVar11) >> 0x12 & 0x3ff));
    lVar19 = ((long)iVar3 * 0x2853 - lVar24) - lVar21;
    lVar12 = lVar12 + (param_5 & 0xffffffff);
    lVar18 = lVar16 + lVar17;
    *(undefined1 *)(lVar12 + 9) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar14 - lVar11) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar12 + 1) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar18 + lVar19) >> 0x12 & 0x3ff));
    lVar14 = (iVar3 - lVar22) * 0x2000 + (long)iVar5 * -0x2000;
    lVar8 = lVar8 + ((long)iVar4 * 0x249d + (long)iVar4 * -0xdfc) * -2;
    *(undefined1 *)(lVar12 + 8) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar18 - lVar19) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar12 + 2) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar8 + lVar14) >> 0x12 & 0x3ff));
    lVar16 = lVar16 - lVar17;
    lVar11 = (lVar21 - lVar24) + (long)iVar3 * 0x148c;
    *(undefined1 *)(lVar12 + 7) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar8 - lVar14) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar12 + 3) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar16 + lVar11) >> 0x12 & 0x3ff));
    lVar20 = (long)iVar3 * 0x714 + lVar2 * -0x1e6f + lVar20;
    *(undefined1 *)(lVar12 + 6) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar16 - lVar11) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar12 + 4) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar6 + lVar20) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar12 + 5) =
         *(undefined1 *)(lVar23 + ((ulong)(lVar6 - lVar20) >> 0x12 & 0x3ff));
    plVar9 = (long *)(plVar10);
  } while (plVar10 != param_4 + 5);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_10x5(0x8b24a8UL, (void *)static_cast<void (*)(long, long, short *, long *, ulong)>(&jpeg_idct_10x5));
