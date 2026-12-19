#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_4x8 @ 0x9b4590

void jpeg_idct_4x8(long param_1,long param_2,long param_3,long *param_4,uint param_5)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  long lVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  int iVar13;
  int iVar14;
  ulong uVar15;
  int iVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  int *piVar23;
  int *piVar24;
  long lVar25;
  long *plVar26;
  long *plVar27;
  int local_80 [4];
  int local_70 [4];
  int local_60 [4];
  int local_50 [4];
  int local_40 [4];
  int local_30 [4];
  int local_20 [4];
  int local_10 [4];
  
  lVar22 = param_3 + 2;
  lVar25 = *(long *)(param_1 + 0x1b8) + -0x180;
  piVar24 = (int *)(local_80);
  piVar23 = (int *)(*(int **)(param_2 + 0x58));
  do {
    iVar13 = (int)*(short *)(lVar22 + 0x1e);
    if ((*(short *)(lVar22 + 0xe) == 0) && (*(short *)(lVar22 + 0x1e) == 0)) {
      iVar4 = (int)*(short *)(lVar22 + 0x2e);
      if (*(short *)(lVar22 + 0x2e) != 0) {
        iVar10 = (int)*(short *)(lVar22 + 0x5e);
        iVar16 = (int)*(short *)(lVar22 + 0x6e);
        iVar6 = (int)*(short *)(lVar22 + 0x4e);
        iVar14 = (int)*(short *)(lVar22 + 0x3e);
        goto LAB_009b4618;
      }
      iVar13 = (int)*(short *)(lVar22 + 0x3e);
      iVar14 = (int)*(short *)(lVar22 + 0x3e);
      if (iVar14 != 0) {
        iVar10 = (int)*(short *)(lVar22 + 0x5e);
        iVar16 = (int)*(short *)(lVar22 + 0x6e);
        iVar6 = (int)*(short *)(lVar22 + 0x4e);
        iVar13 = 0;
        goto LAB_009b4618;
      }
      sVar1 = *(short *)(lVar22 + 0x4e);
      iVar10 = (int)*(short *)(lVar22 + 0x5e);
      iVar6 = (int)sVar1;
      if (iVar6 != 0) {
        iVar16 = (int)*(short *)(lVar22 + 0x6e);
        iVar4 = 0;
        goto LAB_009b4618;
      }
      iVar16 = (int)*(short *)(lVar22 + 0x6e);
      if (*(short *)(lVar22 + 0x5e) != 0) {
        iVar4 = 0;
        iVar13 = (int)sVar1;
        iVar14 = (int)sVar1;
        goto LAB_009b4618;
      }
      if (iVar16 != 0) {
        iVar6 = 0;
        iVar4 = 0;
        iVar14 = 0;
        iVar13 = 0;
        goto LAB_009b4618;
      }
      iVar13 = (int)*(short *)(lVar22 + -2) * *piVar23 * 4;
      *piVar24 = iVar13;
      piVar24[4] = iVar13;
      piVar24[8] = iVar13;
      piVar24[0xc] = iVar13;
      piVar24[0x10] = iVar13;
      piVar24[0x14] = iVar13;
      piVar24[0x18] = iVar13;
      piVar24[0x1c] = iVar13;
    }
    else {
      iVar10 = (int)*(short *)(lVar22 + 0x5e);
      iVar14 = (int)*(short *)(lVar22 + 0x3e);
      iVar16 = (int)*(short *)(lVar22 + 0x6e);
      iVar6 = (int)*(short *)(lVar22 + 0x4e);
      iVar4 = (int)*(short *)(lVar22 + 0x2e);
LAB_009b4618:
      iVar16 = iVar16 * piVar23[0x38];
      iVar6 = iVar6 * piVar23[0x28];
      iVar4 = iVar4 * piVar23[0x18];
      iVar2 = (int)*(short *)(lVar22 + 0xe) * piVar23[8];
      lVar8 = (long)iVar16 + (long)iVar4;
      lVar12 = (long)iVar6 + (long)iVar2;
      lVar18 = (lVar8 + lVar12) * 0x25a1;
      lVar17 = lVar18 + lVar8 * -0x3ec5;
      lVar21 = ((long)iVar6 + (long)iVar4) * -0x5203;
      lVar18 = lVar18 + lVar12 * -0xc7c;
      lVar7 = ((long)iVar16 + (long)iVar2) * -0x1ccd;
      uVar3 = (int)*(short *)(lVar22 + -2) * *piVar23;
      lVar19 = ((long)(iVar10 * piVar23[0x30]) + (long)(iVar13 * piVar23[0x10])) * 0x1151;
      uVar15 = -(ulong)((uint)(iVar14 * piVar23[0x20]) >> 0x1f) & 0xffffe00000000000 |
               (ulong)(uint)(iVar14 * piVar23[0x20]) << 0xd;
      lVar8 = (-(ulong)(uVar3 >> 0x1f) & 0xffffe00000000000 | (ulong)uVar3 << 0xd) + 0x400;
      lVar12 = lVar8 + uVar15;
      lVar8 = lVar8 - uVar15;
      lVar11 = lVar19 + (long)(iVar13 * piVar23[0x10]) * 0x187e;
      lVar9 = lVar7 + lVar18 + (long)iVar2 * 0x300b;
      lVar19 = lVar19 + (long)(iVar10 * piVar23[0x30]) * -0x3b21;
      lVar20 = lVar21 + lVar18 + (long)iVar6 * 0x41b3;
      lVar18 = lVar8 + lVar19;
      lVar5 = lVar7 + lVar17 + (long)iVar16 * 0x98e;
      lVar17 = lVar21 + lVar17 + (long)iVar4 * 0x6254;
      lVar7 = lVar12 + lVar11;
      lVar8 = lVar8 - lVar19;
      lVar12 = lVar12 - lVar11;
      piVar24[4] = (int)(lVar18 + lVar17 >> 0xb);
      piVar24[8] = (int)(lVar8 + lVar20 >> 0xb);
      *piVar24 = (int)(lVar7 + lVar9 >> 0xb);
      piVar24[0x1c] = (int)(lVar7 - lVar9 >> 0xb);
      piVar24[0x18] = (int)(lVar18 - lVar17 >> 0xb);
      piVar24[0x14] = (int)(lVar8 - lVar20 >> 0xb);
      piVar24[0xc] = (int)(lVar12 + lVar5 >> 0xb);
      piVar24[0x10] = (int)(lVar12 - lVar5 >> 0xb);
    }
    piVar24 = (int *)(piVar24 + 1);
    lVar22 = lVar22 + 2;
    piVar23 = (int *)(piVar23 + 1);
    if (lVar22 == param_3 + 10) {
      piVar24 = (int *)(local_80);
      plVar26 = (long *)(param_4);
      do {
        plVar27 = (long *)(plVar26 + 1);
        lVar8 = ((long)piVar24[3] + (long)piVar24[1]) * 0x1151;
        lVar7 = lVar8 + (long)piVar24[1] * 0x187e;
        lVar18 = ((long)*piVar24 + 0x4010 + (long)piVar24[2]) * 0x2000;
        lVar12 = (((long)*piVar24 + 0x4010) - (long)piVar24[2]) * 0x2000;
        lVar8 = lVar8 + (long)piVar24[3] * -0x3b21;
        lVar22 = *plVar26 + (ulong)param_5;
        *(undefined1 *)(*plVar26 + (ulong)param_5) =
             *(undefined1 *)(lVar25 + ((ulong)(lVar18 + lVar7) >> 0x12 & 0x3ff));
        *(undefined1 *)(lVar22 + 3) =
             *(undefined1 *)(lVar25 + ((ulong)(lVar18 - lVar7) >> 0x12 & 0x3ff));
        *(undefined1 *)(lVar22 + 1) =
             *(undefined1 *)(lVar25 + ((ulong)(lVar12 + lVar8) >> 0x12 & 0x3ff));
        *(undefined1 *)(lVar22 + 2) =
             *(undefined1 *)(lVar25 + ((ulong)(lVar12 - lVar8) >> 0x12 & 0x3ff));
        piVar24 = (int *)(piVar24 + 4);
        plVar26 = (long *)(plVar27);
      } while (plVar27 != param_4 + 8);
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_jpeg_idct_4x8(0x8b4590UL, (void *)static_cast<void (*)(long, long, long, long *, uint)>(&jpeg_idct_4x8));
