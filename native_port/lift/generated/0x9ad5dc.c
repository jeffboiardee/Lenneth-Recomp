#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_islow @ 0x9ad5dc

void jpeg_idct_islow(long param_1,long param_2,long param_3,long *param_4,uint param_5)

{
  long *plVar1;
  ulong uVar2;
  undefined1 uVar3;
  short sVar4;
  uint uVar5;
  int iVar6;
  long lVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  int iVar13;
  long lVar14;
  long lVar15;
  int iVar16;
  long lVar17;
  long lVar18;
  ulong uVar19;
  long lVar20;
  int iVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  long lVar25;
  long lVar26;
  int *piVar27;
  int *piVar28;
  long lVar29;
  int *piVar30;
  int local_100 [8];
  int local_e0 [8];
  int local_c0 [8];
  int local_a0 [8];
  int local_80 [8];
  int local_60 [8];
  int local_40 [8];
  int local_20 [8];
  
  lVar26 = param_3 + 2;
  piVar28 = (int *)(local_100);
  lVar29 = *(long *)(param_1 + 0x1b8) + -0x180;
  piVar30 = (int *)(piVar28);
  piVar27 = (int *)(*(int **)(param_2 + 0x58));
  do {
    if (*(short *)(lVar26 + 0xe) == 0) {
      iVar13 = (int)*(short *)(lVar26 + 0x1e);
      if (*(short *)(lVar26 + 0x1e) != 0) {
        iVar9 = (int)*(short *)(lVar26 + 0x3e);
        iVar10 = (int)*(short *)(lVar26 + 0x5e);
        iVar16 = (int)*(short *)(lVar26 + 0x6e);
        iVar8 = (int)*(short *)(lVar26 + 0x4e);
        iVar6 = (int)*(short *)(lVar26 + 0x2e);
        goto LAB_009ad65c;
      }
      iVar9 = (int)*(short *)(lVar26 + 0x3e);
      iVar6 = (int)*(short *)(lVar26 + 0x2e);
      if (iVar6 != 0) {
        iVar10 = (int)*(short *)(lVar26 + 0x5e);
        iVar16 = (int)*(short *)(lVar26 + 0x6e);
        iVar8 = (int)*(short *)(lVar26 + 0x4e);
        goto LAB_009ad65c;
      }
      if (*(short *)(lVar26 + 0x3e) != 0) {
        iVar10 = (int)*(short *)(lVar26 + 0x5e);
        iVar16 = (int)*(short *)(lVar26 + 0x6e);
        iVar8 = (int)*(short *)(lVar26 + 0x4e);
        iVar13 = 0;
        goto LAB_009ad65c;
      }
      sVar4 = *(short *)(lVar26 + 0x4e);
      iVar10 = (int)*(short *)(lVar26 + 0x5e);
      iVar8 = (int)sVar4;
      if (iVar8 != 0) {
        iVar16 = (int)*(short *)(lVar26 + 0x6e);
        iVar6 = 0;
        iVar13 = 0;
        goto LAB_009ad65c;
      }
      iVar16 = (int)*(short *)(lVar26 + 0x6e);
      if (*(short *)(lVar26 + 0x5e) != 0) {
        iVar9 = (int)sVar4;
        iVar13 = (int)sVar4;
        iVar6 = 0;
        goto LAB_009ad65c;
      }
      if (iVar16 != 0) {
        iVar8 = 0;
        iVar6 = 0;
        iVar13 = 0;
        iVar9 = 0;
        goto LAB_009ad65c;
      }
      iVar13 = (int)*(short *)(lVar26 + -2) * *piVar27 * 4;
      *piVar30 = iVar13;
      piVar30[8] = iVar13;
      piVar30[0x10] = iVar13;
      piVar30[0x18] = iVar13;
      piVar30[0x20] = iVar13;
      piVar30[0x28] = iVar13;
      piVar30[0x30] = iVar13;
      piVar30[0x38] = iVar13;
    }
    else {
      iVar9 = (int)*(short *)(lVar26 + 0x3e);
      iVar13 = (int)*(short *)(lVar26 + 0x1e);
      iVar10 = (int)*(short *)(lVar26 + 0x5e);
      iVar16 = (int)*(short *)(lVar26 + 0x6e);
      iVar8 = (int)*(short *)(lVar26 + 0x4e);
      iVar6 = (int)*(short *)(lVar26 + 0x2e);
LAB_009ad65c:
      iVar8 = iVar8 * piVar27[0x28];
      iVar6 = iVar6 * piVar27[0x18];
      iVar16 = iVar16 * piVar27[0x38];
      iVar21 = (int)*(short *)(lVar26 + 0xe) * piVar27[8];
      lVar7 = (long)iVar16 + (long)iVar6;
      lVar15 = (long)iVar8 + (long)iVar21;
      lVar18 = (lVar7 + lVar15) * 0x25a1;
      lVar17 = lVar18 + lVar7 * -0x3ec5;
      lVar24 = ((long)iVar8 + (long)iVar6) * -0x5203;
      lVar22 = ((long)(iVar10 * piVar27[0x30]) + (long)(iVar13 * piVar27[0x10])) * 0x1151;
      lVar18 = lVar18 + lVar15 * -0xc7c;
      lVar11 = ((long)iVar16 + (long)iVar21) * -0x1ccd;
      uVar5 = (int)*(short *)(lVar26 + -2) * *piVar27;
      lVar7 = (-(ulong)(uVar5 >> 0x1f) & 0xffffe00000000000 | (ulong)uVar5 << 0xd) + 0x400;
      uVar19 = -(ulong)((uint)(iVar9 * piVar27[0x20]) >> 0x1f) & 0xffffe00000000000 |
               (ulong)(uint)(iVar9 * piVar27[0x20]) << 0xd;
      lVar15 = lVar7 + uVar19;
      lVar7 = lVar7 - uVar19;
      lVar14 = lVar22 + (long)(iVar13 * piVar27[0x10]) * 0x187e;
      lVar12 = lVar11 + lVar18 + (long)iVar21 * 0x300b;
      lVar25 = lVar15 + lVar14;
      lVar22 = lVar22 + (long)(iVar10 * piVar27[0x30]) * -0x3b21;
      lVar18 = lVar24 + lVar18 + (long)iVar8 * 0x41b3;
      lVar15 = lVar15 - lVar14;
      lVar14 = lVar11 + lVar17 + (long)iVar16 * 0x98e;
      lVar17 = lVar24 + lVar17 + (long)iVar6 * 0x6254;
      lVar11 = lVar7 + lVar22;
      lVar7 = lVar7 - lVar22;
      piVar30[8] = (int)(lVar11 + lVar17 >> 0xb);
      piVar30[0x10] = (int)(lVar7 + lVar18 >> 0xb);
      *piVar30 = (int)(lVar25 + lVar12 >> 0xb);
      piVar30[0x38] = (int)(lVar25 - lVar12 >> 0xb);
      piVar30[0x30] = (int)(lVar11 - lVar17 >> 0xb);
      piVar30[0x28] = (int)(lVar7 - lVar18 >> 0xb);
      piVar30[0x18] = (int)(lVar15 + lVar14 >> 0xb);
      piVar30[0x20] = (int)(lVar15 - lVar14 >> 0xb);
    }
    piVar30 = (int *)(piVar30 + 1);
    lVar26 = lVar26 + 2;
    piVar27 = (int *)(piVar27 + 1);
  } while (lVar26 != param_3 + 0x12);
  uVar19 = (ulong)param_5;
  plVar1 = (long *)(param_4 + 8);
  do {
    iVar13 = piVar28[1];
    lVar7 = *param_4;
    uVar2 = (long)*piVar28 + 0x4010;
    lVar26 = lVar7 + uVar19;
    if (iVar13 == 0) {
      iVar6 = piVar28[2];
      if (iVar6 != 0) {
        iVar9 = piVar28[4];
        iVar10 = piVar28[6];
        iVar21 = piVar28[7];
        iVar16 = piVar28[5];
        iVar8 = piVar28[3];
        goto LAB_009ad848;
      }
      iVar8 = piVar28[3];
      iVar9 = piVar28[4];
      if (iVar8 != 0) {
        iVar10 = piVar28[6];
        iVar21 = piVar28[7];
        iVar16 = piVar28[5];
        goto LAB_009ad848;
      }
      if (iVar9 != 0) {
        iVar10 = piVar28[6];
        iVar21 = piVar28[7];
        iVar16 = piVar28[5];
        iVar6 = 0;
        goto LAB_009ad848;
      }
      iVar16 = piVar28[5];
      iVar10 = piVar28[6];
      if (iVar16 != 0) {
        iVar21 = piVar28[7];
        iVar6 = 0;
        iVar8 = 0;
        goto LAB_009ad848;
      }
      iVar21 = piVar28[7];
      if (iVar10 != 0) {
        iVar6 = 0;
        iVar9 = 0;
        iVar8 = 0;
        goto LAB_009ad848;
      }
      if (iVar21 != 0) {
        iVar6 = 0;
        iVar9 = 0;
        iVar16 = 0;
        iVar8 = 0;
        goto LAB_009ad848;
      }
      uVar3 = *(undefined1 *)(lVar29 + (uVar2 >> 5 & 0x3ff));
      *(undefined1 *)(lVar7 + uVar19) = uVar3;
      *(undefined1 *)(lVar26 + 1) = uVar3;
      *(undefined1 *)(lVar26 + 2) = uVar3;
      *(undefined1 *)(lVar26 + 3) = uVar3;
      *(undefined1 *)(lVar26 + 4) = uVar3;
      *(undefined1 *)(lVar26 + 5) = uVar3;
      *(undefined1 *)(lVar26 + 6) = uVar3;
      *(undefined1 *)(lVar26 + 7) = uVar3;
    }
    else {
      iVar9 = piVar28[4];
      iVar6 = piVar28[2];
      iVar10 = piVar28[6];
      iVar21 = piVar28[7];
      iVar16 = piVar28[5];
      iVar8 = piVar28[3];
LAB_009ad848:
      lVar15 = (long)iVar21 + (long)iVar8;
      lVar25 = (long)iVar16 + (long)iVar13;
      lVar12 = (lVar15 + lVar25) * 0x25a1;
      lVar18 = lVar12 + lVar25 * -0xc7c;
      lVar17 = ((long)iVar21 + (long)iVar13) * -0x1ccd;
      lVar25 = ((long)iVar10 + (long)iVar6) * 0x1151;
      lVar20 = lVar25 + (long)iVar6 * 0x187e;
      lVar14 = lVar17 + lVar18 + (long)iVar13 * 0x300b;
      lVar12 = lVar12 + lVar15 * -0x3ec5;
      lVar22 = (uVar2 + (long)iVar9) * 0x2000;
      lVar15 = lVar22 + lVar20;
      lVar24 = ((long)iVar16 + (long)iVar8) * -0x5203;
      lVar25 = lVar25 + (long)iVar10 * -0x3b21;
      lVar23 = lVar24 + lVar12 + (long)iVar8 * 0x6254;
      lVar11 = (uVar2 - (long)iVar9) * 0x2000;
      *(undefined1 *)(lVar7 + uVar19) =
           *(undefined1 *)(lVar29 + ((ulong)(lVar15 + lVar14) >> 0x12 & 0x3ff));
      lVar7 = lVar11 + lVar25;
      *(undefined1 *)(lVar26 + 7) =
           *(undefined1 *)(lVar29 + ((ulong)(lVar15 - lVar14) >> 0x12 & 0x3ff));
      lVar11 = lVar11 - lVar25;
      lVar15 = lVar24 + lVar18 + (long)iVar16 * 0x41b3;
      *(undefined1 *)(lVar26 + 1) =
           *(undefined1 *)(lVar29 + ((ulong)(lVar7 + lVar23) >> 0x12 & 0x3ff));
      lVar22 = lVar22 - lVar20;
      *(undefined1 *)(lVar26 + 6) =
           *(undefined1 *)(lVar29 + ((ulong)(lVar7 - lVar23) >> 0x12 & 0x3ff));
      lVar7 = lVar17 + lVar12 + (long)iVar21 * 0x98e;
      *(undefined1 *)(lVar26 + 2) =
           *(undefined1 *)(lVar29 + ((ulong)(lVar11 + lVar15) >> 0x12 & 0x3ff));
      *(undefined1 *)(lVar26 + 5) =
           *(undefined1 *)(lVar29 + ((ulong)(lVar11 - lVar15) >> 0x12 & 0x3ff));
      *(undefined1 *)(lVar26 + 3) =
           *(undefined1 *)(lVar29 + ((ulong)(lVar22 + lVar7) >> 0x12 & 0x3ff));
      *(undefined1 *)(lVar26 + 4) =
           *(undefined1 *)(lVar29 + ((ulong)(lVar22 - lVar7) >> 0x12 & 0x3ff));
    }
    piVar28 = (int *)(piVar28 + 8);
    param_4 = param_4 + 1;
    if (param_4 == plVar1) {
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_jpeg_idct_islow(0x8ad5dcUL, (void *)static_cast<void (*)(long, long, long, long *, uint)>(&jpeg_idct_islow));
