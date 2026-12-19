#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_16x8 @ 0x9b16e0

void jpeg_idct_16x8(long param_1,long param_2,long param_3,long *param_4,uint param_5)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  int iVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  int iVar15;
  ulong uVar16;
  long lVar17;
  int iVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  long lVar24;
  long lVar25;
  long lVar26;
  long lVar27;
  long lVar28;
  long *plVar29;
  int *piVar30;
  long lVar31;
  long lVar32;
  long lVar33;
  long lVar34;
  int *piVar35;
  long *local_128;
  int local_100 [8];
  int local_e0 [8];
  int local_c0 [8];
  int local_a0 [8];
  int local_80 [8];
  int local_60 [8];
  int local_40 [8];
  int local_20 [8];
  
  lVar26 = param_3 + 2;
  lVar33 = *(long *)(param_1 + 0x1b8) + -0x180;
  piVar30 = (int *)(local_100);
  piVar35 = (int *)(*(int **)(param_2 + 0x58));
  do {
    iVar6 = (int)*(short *)(lVar26 + 0x1e);
    if ((*(short *)(lVar26 + 0xe) == 0) && (*(short *)(lVar26 + 0x1e) == 0)) {
      iVar4 = (int)*(short *)(lVar26 + 0x2e);
      if (*(short *)(lVar26 + 0x2e) != 0) {
        iVar11 = (int)*(short *)(lVar26 + 0x5e);
        iVar15 = (int)*(short *)(lVar26 + 0x3e);
        iVar18 = (int)*(short *)(lVar26 + 0x6e);
        iVar5 = (int)*(short *)(lVar26 + 0x4e);
        goto LAB_009b1760;
      }
      iVar15 = (int)*(short *)(lVar26 + 0x3e);
      if (iVar15 != 0) {
        iVar11 = (int)*(short *)(lVar26 + 0x5e);
        iVar18 = (int)*(short *)(lVar26 + 0x6e);
        iVar5 = (int)*(short *)(lVar26 + 0x4e);
        iVar6 = 0;
        goto LAB_009b1760;
      }
      sVar1 = *(short *)(lVar26 + 0x4e);
      iVar11 = (int)*(short *)(lVar26 + 0x5e);
      iVar5 = (int)sVar1;
      if (iVar5 != 0) {
        iVar18 = (int)*(short *)(lVar26 + 0x6e);
        iVar6 = (int)*(short *)(lVar26 + 0x3e);
        iVar4 = 0;
        goto LAB_009b1760;
      }
      iVar18 = (int)*(short *)(lVar26 + 0x6e);
      if (*(short *)(lVar26 + 0x5e) != 0) {
        iVar6 = (int)sVar1;
        iVar15 = (int)sVar1;
        iVar4 = 0;
        goto LAB_009b1760;
      }
      if (iVar18 != 0) {
        iVar5 = 0;
        iVar4 = 0;
        iVar15 = 0;
        iVar6 = 0;
        goto LAB_009b1760;
      }
      iVar6 = (int)*(short *)(lVar26 + -2) * *piVar35 * 4;
      *piVar30 = iVar6;
      piVar30[8] = iVar6;
      piVar30[0x10] = iVar6;
      piVar30[0x18] = iVar6;
      piVar30[0x20] = iVar6;
      piVar30[0x28] = iVar6;
      piVar30[0x30] = iVar6;
      piVar30[0x38] = iVar6;
    }
    else {
      iVar11 = (int)*(short *)(lVar26 + 0x5e);
      iVar15 = (int)*(short *)(lVar26 + 0x3e);
      iVar18 = (int)*(short *)(lVar26 + 0x6e);
      iVar5 = (int)*(short *)(lVar26 + 0x4e);
      iVar4 = (int)*(short *)(lVar26 + 0x2e);
LAB_009b1760:
      iVar18 = iVar18 * piVar35[0x38];
      iVar5 = iVar5 * piVar35[0x28];
      iVar4 = iVar4 * piVar35[0x18];
      iVar2 = (int)*(short *)(lVar26 + 0xe) * piVar35[8];
      lVar8 = (long)iVar18 + (long)iVar4;
      lVar13 = (long)iVar5 + (long)iVar2;
      lVar22 = (lVar8 + lVar13) * 0x25a1;
      lVar20 = lVar22 + lVar8 * -0x3ec5;
      lVar22 = lVar22 + lVar13 * -0xc7c;
      lVar7 = ((long)iVar18 + (long)iVar2) * -0x1ccd;
      lVar25 = ((long)iVar5 + (long)iVar4) * -0x5203;
      lVar23 = ((long)(iVar11 * piVar35[0x30]) + (long)(iVar6 * piVar35[0x10])) * 0x1151;
      uVar3 = (int)*(short *)(lVar26 + -2) * *piVar35;
      lVar12 = lVar23 + (long)(iVar6 * piVar35[0x10]) * 0x187e;
      lVar23 = lVar23 + (long)(iVar11 * piVar35[0x30]) * -0x3b21;
      uVar16 = -(ulong)((uint)(iVar15 * piVar35[0x20]) >> 0x1f) & 0xffffe00000000000 |
               (ulong)(uint)(iVar15 * piVar35[0x20]) << 0xd;
      lVar8 = (-(ulong)(uVar3 >> 0x1f) & 0xffffe00000000000 | (ulong)uVar3 << 0xd) + 0x400;
      lVar13 = lVar8 + uVar16;
      lVar8 = lVar8 - uVar16;
      lVar21 = lVar8 + lVar23;
      lVar9 = lVar7 + lVar22 + (long)iVar2 * 0x300b;
      lVar22 = lVar25 + lVar22 + (long)iVar5 * 0x41b3;
      lVar8 = lVar8 - lVar23;
      lVar7 = lVar7 + lVar20 + (long)iVar18 * 0x98e;
      lVar20 = lVar25 + lVar20 + (long)iVar4 * 0x6254;
      lVar23 = lVar13 + lVar12;
      lVar13 = lVar13 - lVar12;
      piVar30[8] = (int)(lVar21 + lVar20 >> 0xb);
      piVar30[0x10] = (int)(lVar8 + lVar22 >> 0xb);
      *piVar30 = (int)(lVar23 + lVar9 >> 0xb);
      piVar30[0x38] = (int)(lVar23 - lVar9 >> 0xb);
      piVar30[0x30] = (int)(lVar21 - lVar20 >> 0xb);
      piVar30[0x28] = (int)(lVar8 - lVar22 >> 0xb);
      piVar30[0x18] = (int)(lVar13 + lVar7 >> 0xb);
      piVar30[0x20] = (int)(lVar13 - lVar7 >> 0xb);
    }
    piVar30 = (int *)(piVar30 + 1);
    lVar26 = lVar26 + 2;
    piVar35 = (int *)(piVar35 + 1);
    if (lVar26 == param_3 + 0x12) {
      piVar35 = (int *)(local_100);
      local_128 = (long *)(param_4);
      do {
        iVar6 = piVar35[1];
        iVar4 = piVar35[3];
        lVar17 = (long)iVar6;
        lVar27 = (long)iVar4;
        lVar19 = (long)piVar35[5];
        lVar25 = (long)piVar35[7];
        iVar15 = piVar35[4];
        lVar7 = (lVar17 + lVar27) * 0x2b4e;
        iVar5 = piVar35[2];
        lVar32 = (lVar17 + lVar19) * 0x27e9;
        iVar11 = piVar35[6];
        lVar28 = (lVar17 + lVar25) * 0x22fc;
        lVar14 = ((long)*piVar35 + 0x4010) * 0x2000;
        lVar34 = ((long)iVar5 - (long)iVar11) * 0x2c63;
        lVar20 = lVar34 + (long)iVar11 * 0x5203;
        lVar26 = lVar14 + (long)iVar15 * 0x29cf;
        lVar12 = lVar7 + lVar32 + lVar28 + (long)iVar6 * -0x492a;
        lVar8 = lVar26 + lVar20;
        lVar9 = (lVar27 + lVar19) * 0x470;
        lVar24 = ((long)iVar5 - (long)iVar11) * 0x8d4;
        plVar29 = (long *)(local_128 + 1);
        lVar13 = *local_128;
        lVar31 = lVar24 + (long)iVar5 * 0x1ccd;
        *(undefined1 *)(lVar13 + (ulong)param_5) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar8 + lVar12) >> 0x12 & 0x3ff));
        lVar13 = lVar13 + (ulong)param_5;
        lVar10 = (lVar27 + lVar25) * -0x1555;
        lVar21 = lVar14 + (long)iVar15 * 0x1151;
        lVar23 = lVar21 + lVar31;
        lVar7 = lVar9 + (long)iVar4 * 0x24d + lVar7 + lVar10;
        iVar18 = piVar35[5];
        *(undefined1 *)(lVar13 + 0xf) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar8 - lVar12) >> 0x12 & 0x3ff));
        lVar22 = lVar14 + (long)iVar15 * -0x1151;
        lVar34 = lVar34 + (long)iVar5 * -0x133e;
        *(undefined1 *)(lVar13 + 1) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar23 + lVar7) >> 0x12 & 0x3ff));
        lVar8 = lVar22 + lVar34;
        lVar14 = lVar14 + (long)iVar15 * -0x29cf;
        lVar12 = (lVar19 + lVar25) * -0x2b4e;
        lVar9 = lVar9 + (long)iVar18 * -0x2406 + lVar32 + lVar12;
        *(undefined1 *)(lVar13 + 0xe) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar23 - lVar7) >> 0x12 & 0x3ff));
        iVar15 = piVar35[7];
        lVar21 = lVar21 - lVar31;
        *(undefined1 *)(lVar13 + 2) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar8 + lVar9) >> 0x12 & 0x3ff));
        lVar12 = lVar10 + (long)iVar15 * 0x2218 + lVar28 + lVar12;
        lVar24 = lVar24 + (long)iVar11 * -0x1050;
        *(undefined1 *)(lVar13 + 0xd) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar8 - lVar9) >> 0x12 & 0x3ff));
        lVar8 = lVar14 + lVar24;
        lVar10 = (lVar17 - lVar25) * 0x1cb6;
        lVar9 = (lVar27 + lVar25) * -0x27e9;
        lVar14 = lVar14 - lVar24;
        lVar7 = (lVar25 - lVar19) * 0xd23;
        lVar23 = lVar9 + (long)piVar35[7] * 0x6485 + lVar10 + lVar7;
        *(undefined1 *)(lVar13 + 3) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar8 + lVar12) >> 0x12 & 0x3ff));
        *(undefined1 *)(lVar13 + 0xc) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar8 - lVar12) >> 0x12 & 0x3ff));
        lVar25 = (lVar17 + lVar19) * 0x1555;
        lVar12 = (lVar19 - lVar27) * 0x2d09;
        lVar22 = lVar22 - lVar34;
        lVar7 = lVar12 + (long)piVar35[5] * -0x1886 + lVar25 + lVar7;
        *(undefined1 *)(lVar13 + 4) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar14 + lVar23) >> 0x12 & 0x3ff));
        lVar8 = (lVar17 - lVar27) * 0xd23;
        *(undefined1 *)(lVar13 + 0xb) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar14 - lVar23) >> 0x12 & 0x3ff));
        *(undefined1 *)(lVar13 + 5) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar22 + lVar7) >> 0x12 & 0x3ff));
        lVar9 = lVar12 + (long)iVar4 * 0x3f1a + lVar8 + lVar9;
        *(undefined1 *)(lVar13 + 10) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar22 - lVar7) >> 0x12 & 0x3ff));
        lVar26 = lVar26 - lVar20;
        *(undefined1 *)(lVar13 + 6) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar21 + lVar9) >> 0x12 & 0x3ff));
        lVar8 = lVar10 + lVar25 + lVar8 + (long)iVar6 * -0x3abe;
        *(undefined1 *)(lVar13 + 9) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar21 - lVar9) >> 0x12 & 0x3ff));
        *(undefined1 *)(lVar13 + 7) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar26 + lVar8) >> 0x12 & 0x3ff));
        *(undefined1 *)(lVar13 + 8) =
             *(undefined1 *)(lVar33 + ((ulong)(lVar26 - lVar8) >> 0x12 & 0x3ff));
        piVar35 = (int *)(piVar35 + 8);
        local_128 = (long *)(plVar29);
      } while (plVar29 != param_4 + 8);
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_jpeg_idct_16x8(0x8b16e0UL, (void *)static_cast<void (*)(long, long, long, long *, uint)>(&jpeg_idct_16x8));
