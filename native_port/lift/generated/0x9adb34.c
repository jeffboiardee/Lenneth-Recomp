#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_shl(...);
// jpeg_idct_7x7 @ 0x9adb34

void jpeg_idct_7x7(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  short *psVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  short *psVar11;
  long *plVar12;
  long *plVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  int *piVar21;
  int *piVar22;
  long lVar23;
  long lVar24;
  int local_c8 [7];
  int local_ac [7];
  int local_90 [7];
  int local_74 [7];
  int local_58 [7];
  int local_3c [7];
  int local_20 [8];
  
  lVar24 = *(long *)(param_1 + 0x1b8) + -0x180;
  psVar11 = (short *)(param_3);
  piVar21 = (int *)(local_c8);
  piVar22 = (int *)(*(int **)(param_2 + 0x58));
  do {
    psVar1 = (short *)(psVar11 + 1);
    iVar5 = (int)(intptr_t)psVar11[0x30] * piVar22[0x30];
    lVar20 = (long)((int)(intptr_t)psVar11[0x20] * piVar22[0x20]);
    iVar6 = (int)(intptr_t)psVar11[0x10] * piVar22[0x10];
    lVar14 = (long)((int)(intptr_t)psVar11[8] * piVar22[8]);
    lVar8 = (long)((int)(intptr_t)psVar11[0x18] * piVar22[0x18]);
    iVar7 = (int)(intptr_t)psVar11[0x28] * piVar22[0x28];
    lVar2 = (-(ulong)((uint)((int)*psVar11 * *piVar22) >> 0x1f) & 0xffffe00000000000 |
            (ulong)(uint)((int)*psVar11 * *piVar22) << 0xd) + 0x400;
    lVar17 = (long)iVar6 + (long)iVar5;
    lVar15 = lVar2 + lVar17 * 0x28c6;
    lVar18 = (lVar20 - iVar5) * 0x1c37;
    lVar19 = (iVar6 - lVar20) * 0xa12;
    lVar9 = (lVar14 + iVar7) * 0x13a3;
    lVar23 = (lVar14 + lVar8) * 0x1def;
    lVar16 = (lVar8 + iVar7) * -0x2c1f;
    lVar3 = lVar15 + (long)iVar5 * -0x27d + lVar18;
    lVar4 = lVar23 + (lVar14 - lVar8) * -0x573 + lVar9;
    lVar10 = lVar18 + lVar19 + lVar2 + (long)((int)(intptr_t)psVar11[0x20] * piVar22[0x20]) * -0x3aeb;
    lVar18 = lVar23 + (lVar14 - lVar8) * 0x573 + lVar16;
    lVar16 = lVar9 + (long)iVar7 * 0x3bde + lVar16;
    lVar19 = lVar15 + (long)iVar6 * -0x4f0f + lVar19;
    *piVar21 = (int)(lVar3 + lVar4 >> 0xb);
    piVar21[7] = (int)(lVar10 + lVar18 >> 0xb);
    piVar21[0x2a] = (int)(lVar3 - lVar4 >> 0xb);
    piVar21[0x23] = (int)(lVar10 - lVar18 >> 0xb);
    piVar21[0xe] = (int)(lVar19 + lVar16 >> 0xb);
    piVar21[0x1c] = (int)(lVar19 - lVar16 >> 0xb);
    piVar21[0x15] = (int)(lVar2 + (lVar20 - lVar17) * 0x2d41 >> 0xb);
    psVar11 = (short *)(psVar1);
    piVar21 = (int *)(piVar21 + 1);
    piVar22 = (int *)(piVar22 + 1);
  } while (psVar1 != param_3 + 7);
  plVar12 = (long *)(param_4);
  piVar21 = (int *)(local_c8);
  do {
    iVar5 = piVar21[2];
    lVar19 = (long)piVar21[3];
    lVar17 = (long)piVar21[1];
    iVar6 = piVar21[6];
    iVar7 = piVar21[4];
    lVar8 = (long)iVar7;
    lVar2 = (long)iVar5 + (long)iVar6;
    lVar9 = ((long)*piVar21 + 0x4010) * 0x2000;
    lVar14 = (decltype(lVar14))NEON_shl((lVar17 - lVar19) * 0x2d,5);
    lVar4 = (lVar17 + lVar19) * 0x1def;
    lVar15 = lVar9 + lVar2 * 0x28c6;
    lVar23 = (lVar8 - iVar6) * 0x1c37;
    lVar10 = (lVar17 + piVar21[5]) * 0x13a3;
    lVar14 = lVar14 + (lVar17 - lVar19) * -0x2d;
    plVar13 = (long *)(plVar12 + 1);
    lVar18 = *plVar12;
    lVar17 = lVar15 + (long)iVar6 * -0x27d + lVar23;
    lVar3 = (lVar4 - lVar14) + lVar10;
    lVar16 = (iVar5 - lVar8) * 0xa12;
    lVar19 = (lVar19 + piVar21[5]) * -0x2c1f;
    *(undefined1 *)(lVar18 + (ulong)param_5) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar17 + lVar3) >> 0x12 & 0x3ff));
    lVar4 = lVar4 + lVar14 + lVar19;
    lVar23 = lVar23 + lVar16 + lVar9 + (long)iVar7 * -0x3aeb;
    lVar18 = lVar18 + (ulong)param_5;
    iVar6 = piVar21[5];
    *(undefined1 *)(lVar18 + 6) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar17 - lVar3) >> 0x12 & 0x3ff));
    lVar16 = lVar15 + (long)iVar5 * -0x4f0f + lVar16;
    *(undefined1 *)(lVar18 + 1) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar23 + lVar4) >> 0x12 & 0x3ff));
    lVar19 = lVar10 + (long)iVar6 * 0x3bde + lVar19;
    *(undefined1 *)(lVar18 + 5) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar23 - lVar4) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar18 + 2) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar16 + lVar19) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar18 + 4) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar16 - lVar19) >> 0x12 & 0x3ff));
    *(undefined1 *)(lVar18 + 3) =
         *(undefined1 *)(lVar24 + ((ulong)(lVar9 + (lVar8 - lVar2) * 0x2d41) >> 0x12 & 0x3ff));
    plVar12 = (long *)(plVar13);
    piVar21 = (int *)(piVar21 + 7);
  } while (plVar13 != param_4 + 7);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_7x7(0x8adb34UL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_7x7));
