#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_ifast @ 0x9ad160

void jpeg_idct_ifast(long param_1,long param_2,long param_3,long *param_4,ulong param_5)

{
  uint uVar1;
  long *plVar2;
  int iVar3;
  undefined1 uVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  long lVar14;
  int *piVar15;
  long lVar16;
  int *piVar17;
  int iVar18;
  long lVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int local_100 [16];
  int local_c0 [8];
  int local_a0 [8];
  int local_80 [8];
  int local_60 [8];
  int local_40 [8];
  int local_20 [8];
  
  lVar14 = param_3 + 2;
  piVar15 = (int *)(local_100);
  lVar16 = *(long *)(param_1 + 0x1b8) + -0x180;
  piVar17 = (int *)(piVar15);
  piVar9 = (int *)(*(int **)(param_2 + 0x58));
  do {
    iVar13 = (int)*(short *)(lVar14 + 0x1e);
    if ((*(short *)(lVar14 + 0xe) == 0) && (*(short *)(lVar14 + 0x1e) == 0)) {
      iVar11 = (int)*(short *)(lVar14 + 0x2e);
      iVar18 = (int)*(short *)(lVar14 + 0x3e);
      if (*(short *)(lVar14 + 0x2e) != 0) {
        iVar21 = (int)*(short *)(lVar14 + 0x5e);
        iVar12 = (int)*(short *)(lVar14 + 0x4e);
        iVar10 = (int)*(short *)(lVar14 + 0x6e);
        goto LAB_009ad1c4;
      }
      if (*(short *)(lVar14 + 0x3e) != 0) {
        iVar21 = (int)*(short *)(lVar14 + 0x5e);
        iVar12 = (int)*(short *)(lVar14 + 0x4e);
        iVar10 = (int)*(short *)(lVar14 + 0x6e);
        iVar13 = 0;
        goto LAB_009ad1c4;
      }
      sVar5 = *(short *)(lVar14 + 0x4e);
      iVar21 = (int)*(short *)(lVar14 + 0x5e);
      iVar12 = (int)sVar5;
      if (iVar12 != 0) {
        iVar10 = (int)*(short *)(lVar14 + 0x6e);
        iVar11 = 0;
        iVar13 = 0;
        goto LAB_009ad1c4;
      }
      iVar10 = (int)*(short *)(lVar14 + 0x6e);
      if (*(short *)(lVar14 + 0x5e) != 0) {
        iVar13 = (int)sVar5;
        iVar18 = (int)sVar5;
        iVar11 = 0;
        goto LAB_009ad1c4;
      }
      if (iVar10 != 0) {
        iVar11 = 0;
        iVar12 = 0;
        iVar18 = 0;
        iVar13 = 0;
        goto LAB_009ad1c4;
      }
      iVar13 = (int)*(short *)(lVar14 + -2) * *piVar9;
      *piVar17 = iVar13;
      piVar17[8] = iVar13;
      piVar17[0x10] = iVar13;
      piVar17[0x18] = iVar13;
      piVar17[0x20] = iVar13;
      piVar17[0x28] = iVar13;
      piVar17[0x30] = iVar13;
      piVar17[0x38] = iVar13;
    }
    else {
      iVar18 = (int)*(short *)(lVar14 + 0x3e);
      iVar21 = (int)*(short *)(lVar14 + 0x5e);
      iVar11 = (int)*(short *)(lVar14 + 0x2e);
      iVar12 = (int)*(short *)(lVar14 + 0x4e);
      iVar10 = (int)*(short *)(lVar14 + 0x6e);
LAB_009ad1c4:
      iVar7 = iVar12 * piVar9[0x28] - iVar11 * piVar9[0x18];
      iVar11 = iVar12 * piVar9[0x28] + iVar11 * piVar9[0x18];
      iVar12 = (int)*(short *)(lVar14 + 0xe) * piVar9[8];
      iVar8 = iVar12 - iVar10 * piVar9[0x38];
      iVar12 = iVar12 + iVar10 * piVar9[0x38];
      iVar10 = iVar12 + iVar11;
      iVar6 = (int)*(short *)(lVar14 + -2) * *piVar9;
      iVar20 = iVar13 * piVar9[0x10] + iVar21 * piVar9[0x30];
      iVar22 = (int)((ulong)((long)(iVar7 + iVar8) * 0x1d9) >> 8);
      iVar3 = iVar6 + iVar18 * piVar9[0x20];
      iVar7 = (iVar22 - (int)((ulong)((long)iVar7 * 0x29d) >> 8)) - iVar10;
      iVar21 = (int)((ulong)((long)(iVar13 * piVar9[0x10] - iVar21 * piVar9[0x30]) * 0x16a) >> 8) -
               iVar20;
      iVar6 = iVar6 - iVar18 * piVar9[0x20];
      iVar13 = iVar3 + iVar20;
      iVar18 = (int)((ulong)((long)(iVar12 - iVar11) * 0x16a) >> 8) - iVar7;
      iVar3 = iVar3 - iVar20;
      iVar11 = iVar6 + iVar21;
      iVar6 = iVar6 - iVar21;
      iVar12 = (iVar22 - (int)((ulong)((long)iVar8 * 0x115) >> 8)) - iVar18;
      *piVar17 = iVar13 + iVar10;
      piVar17[8] = iVar11 + iVar7;
      piVar17[0x30] = iVar11 - iVar7;
      piVar17[0x38] = iVar13 - iVar10;
      piVar17[0x10] = iVar6 + iVar18;
      piVar17[0x28] = iVar6 - iVar18;
      piVar17[0x18] = iVar3 + iVar12;
      piVar17[0x20] = iVar3 - iVar12;
    }
    piVar17 = (int *)(piVar17 + 1);
    lVar14 = lVar14 + 2;
    piVar9 = (int *)(piVar9 + 1);
  } while (lVar14 != param_3 + 0x12);
  param_5 = param_5 & 0xffffffff;
  plVar2 = (long *)(param_4 + 8);
  do {
    iVar13 = piVar15[1];
    lVar19 = *param_4;
    uVar1 = *piVar15 + 0x4010;
    lVar14 = lVar19 + param_5;
    if (iVar13 == 0) {
      iVar11 = piVar15[2];
      if (iVar11 != 0) {
        iVar18 = piVar15[4];
        iVar21 = piVar15[6];
        iVar10 = piVar15[5];
        iVar12 = piVar15[3];
        iVar20 = piVar15[7];
        goto LAB_009ad338;
      }
      iVar12 = piVar15[3];
      iVar18 = piVar15[4];
      if (iVar12 != 0) {
        iVar21 = piVar15[6];
        iVar10 = piVar15[5];
        iVar20 = piVar15[7];
        goto LAB_009ad338;
      }
      if (iVar18 != 0) {
        iVar21 = piVar15[6];
        iVar10 = piVar15[5];
        iVar20 = piVar15[7];
        iVar11 = 0;
        goto LAB_009ad338;
      }
      iVar10 = piVar15[5];
      iVar21 = piVar15[6];
      if (iVar10 != 0) {
        iVar20 = piVar15[7];
        iVar11 = 0;
        iVar12 = 0;
        goto LAB_009ad338;
      }
      iVar20 = piVar15[7];
      if (iVar21 != 0) {
        iVar11 = 0;
        iVar18 = 0;
        iVar12 = 0;
        goto LAB_009ad338;
      }
      if (iVar20 != 0) {
        iVar11 = 0;
        iVar18 = 0;
        iVar10 = 0;
        iVar12 = 0;
        goto LAB_009ad338;
      }
      uVar4 = *(undefined1 *)(lVar16 + ((ulong)(uVar1 >> 5) & 0x3ff));
      *(undefined1 *)(lVar19 + param_5) = uVar4;
      *(undefined1 *)(lVar14 + 1) = uVar4;
      *(undefined1 *)(lVar14 + 2) = uVar4;
      *(undefined1 *)(lVar14 + 3) = uVar4;
      *(undefined1 *)(lVar14 + 4) = uVar4;
      *(undefined1 *)(lVar14 + 5) = uVar4;
      *(undefined1 *)(lVar14 + 6) = uVar4;
      *(undefined1 *)(lVar14 + 7) = uVar4;
    }
    else {
      iVar18 = piVar15[4];
      iVar11 = piVar15[2];
      iVar21 = piVar15[6];
      iVar10 = piVar15[5];
      iVar12 = piVar15[3];
      iVar20 = piVar15[7];
LAB_009ad338:
      iVar3 = iVar11 + iVar21;
      iVar6 = iVar13 + iVar20 + iVar10 + iVar12;
      iVar7 = uVar1 + iVar18 + iVar3;
      iVar8 = (int)((ulong)((long)(iVar11 - iVar21) * 0x16a) >> 8) - iVar3;
      iVar22 = (int)((ulong)((long)((iVar10 - iVar12) + (iVar13 - iVar20)) * 0x1d9) >> 8);
      *(undefined1 *)(lVar19 + param_5) =
           *(undefined1 *)(lVar16 + ((ulong)((uint)(iVar7 + iVar6) >> 5) & 0x3ff));
      iVar21 = (iVar22 - (int)((ulong)((long)(iVar10 - iVar12) * 0x29d) >> 8)) - iVar6;
      iVar11 = (uVar1 - iVar18) + iVar8;
      *(undefined1 *)(lVar14 + 7) =
           *(undefined1 *)(lVar16 + ((ulong)((uint)(iVar7 - iVar6) >> 5) & 0x3ff));
      *(undefined1 *)(lVar14 + 1) =
           *(undefined1 *)(lVar16 + ((ulong)((uint)(iVar11 + iVar21) >> 5) & 0x3ff));
      iVar12 = (int)((ulong)((long)((iVar13 + iVar20) - (iVar10 + iVar12)) * 0x16a) >> 8) - iVar21;
      iVar8 = (uVar1 - iVar18) - iVar8;
      *(undefined1 *)(lVar14 + 6) =
           *(undefined1 *)(lVar16 + ((ulong)((uint)(iVar11 - iVar21) >> 5) & 0x3ff));
      iVar13 = (iVar22 - (int)((ulong)((long)(iVar13 - iVar20) * 0x115) >> 8)) - iVar12;
      *(undefined1 *)(lVar14 + 2) =
           *(undefined1 *)(lVar16 + ((ulong)((uint)(iVar8 + iVar12) >> 5) & 0x3ff));
      iVar3 = (uVar1 + iVar18) - iVar3;
      *(undefined1 *)(lVar14 + 5) =
           *(undefined1 *)(lVar16 + ((ulong)((uint)(iVar8 - iVar12) >> 5) & 0x3ff));
      *(undefined1 *)(lVar14 + 3) =
           *(undefined1 *)(lVar16 + ((ulong)((uint)(iVar3 + iVar13) >> 5) & 0x3ff));
      *(undefined1 *)(lVar14 + 4) =
           *(undefined1 *)(lVar16 + ((ulong)((uint)(iVar3 - iVar13) >> 5) & 0x3ff));
    }
    piVar15 = (int *)(piVar15 + 8);
    param_4 = param_4 + 1;
    if (param_4 == plVar2) {
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_jpeg_idct_ifast(0x8ad160UL, (void *)static_cast<void (*)(long, long, long, long *, ulong)>(&jpeg_idct_ifast));
