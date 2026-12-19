#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_float @ 0x9acde8

void jpeg_idct_float(long param_1,long param_2,long param_3,long *param_4,ulong param_5)

{
  short sVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  long *plVar7;
  long *plVar8;
  long lVar9;
  float *pfVar10;
  long lVar11;
  float *pfVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  float local_100 [16];
  float local_c0 [8];
  float local_a0 [8];
  float local_80 [8];
  float local_60 [8];
  float local_40 [8];
  float local_20 [8];
  
  fVar6 = (decltype(fVar6))lift_load(&DAT_009ad15c, 0, 8);
  fVar5 = (decltype(fVar5))lift_load(&DAT_009ad158, 0, 8);
  fVar4 = (decltype(fVar4))lift_load(&DAT_009ad154, 0, 8);
  fVar3 = (decltype(fVar3))lift_load(&DAT_009ad150, 0, 8);
  fVar2 = (decltype(fVar2))lift_load(&DAT_009ad14c, 0, 8);
  pfVar12 = (float *)(local_100);
  lVar9 = param_3 + 2;
  lVar11 = *(long *)(param_1 + 0x1b8) + -0x180;
  pfVar10 = (float *)(*(float **)(param_2 + 0x58));
  do {
    iVar16 = (int)*(short *)(lVar9 + 0x1e);
    if ((*(short *)(lVar9 + 0xe) == 0) && (*(short *)(lVar9 + 0x1e) == 0)) {
      iVar13 = (int)*(short *)(lVar9 + 0x2e);
      iVar14 = (int)*(short *)(lVar9 + 0x3e);
      if (*(short *)(lVar9 + 0x2e) != 0) {
        iVar17 = (int)*(short *)(lVar9 + 0x5e);
        iVar15 = (int)*(short *)(lVar9 + 0x4e);
        iVar18 = (int)*(short *)(lVar9 + 0x6e);
        goto LAB_009ace3c;
      }
      if (*(short *)(lVar9 + 0x3e) != 0) {
        iVar17 = (int)*(short *)(lVar9 + 0x5e);
        iVar15 = (int)*(short *)(lVar9 + 0x4e);
        iVar18 = (int)*(short *)(lVar9 + 0x6e);
        iVar16 = 0;
        goto LAB_009ace3c;
      }
      sVar1 = *(short *)(lVar9 + 0x4e);
      iVar17 = (int)*(short *)(lVar9 + 0x5e);
      iVar15 = (int)sVar1;
      if (iVar15 != 0) {
        iVar18 = (int)*(short *)(lVar9 + 0x6e);
        iVar13 = 0;
        iVar16 = 0;
        goto LAB_009ace3c;
      }
      iVar18 = (int)*(short *)(lVar9 + 0x6e);
      if (*(short *)(lVar9 + 0x5e) != 0) {
        iVar16 = (int)sVar1;
        iVar14 = (int)sVar1;
        iVar13 = 0;
        goto LAB_009ace3c;
      }
      if (iVar18 != 0) {
        iVar15 = 0;
        iVar13 = 0;
        iVar14 = 0;
        iVar16 = 0;
        goto LAB_009ace3c;
      }
      fVar19 = (float)(int)*(short *)(lVar9 + -2) * *pfVar10;
      *pfVar12 = fVar19;
      pfVar12[8] = fVar19;
      pfVar12[0x10] = fVar19;
      pfVar12[0x18] = fVar19;
      pfVar12[0x20] = fVar19;
      pfVar12[0x28] = fVar19;
      pfVar12[0x30] = fVar19;
      pfVar12[0x38] = fVar19;
    }
    else {
      iVar14 = (int)*(short *)(lVar9 + 0x3e);
      iVar17 = (int)*(short *)(lVar9 + 0x5e);
      iVar13 = (int)*(short *)(lVar9 + 0x2e);
      iVar15 = (int)*(short *)(lVar9 + 0x4e);
      iVar18 = (int)*(short *)(lVar9 + 0x6e);
LAB_009ace3c:
      fVar19 = (float)(int)*(short *)(lVar9 + 0xe);
      fVar27 = fVar19 * pfVar10[8] - (float)iVar18 * pfVar10[0x38];
      fVar20 = (float)iVar15 * pfVar10[0x28] - pfVar10[0x18] * (float)iVar13;
      fVar19 = (float)iVar18 * pfVar10[0x38] + pfVar10[8] * fVar19;
      fVar23 = (float)iVar15 * pfVar10[0x28] + pfVar10[0x18] * (float)iVar13;
      fVar21 = fVar20 + fVar27;
      fVar28 = fVar19 + fVar23;
      fVar29 = (float)iVar17 * pfVar10[0x30] + pfVar10[0x10] * (float)iVar16;
      fVar25 = (fVar21 * DAT_009ad154 - fVar20 * DAT_009ad150) - fVar28;
      fVar22 = ((float)iVar16 * pfVar10[0x10] - (float)iVar17 * pfVar10[0x30]) * DAT_009ad14c -
               fVar29;
      fVar24 = (float)iVar14 * pfVar10[0x20] + *pfVar10 * (float)(int)*(short *)(lVar9 + -2);
      fVar19 = (fVar19 - fVar23) * DAT_009ad14c - fVar25;
      fVar20 = (float)(int)*(short *)(lVar9 + -2) * *pfVar10 - (float)iVar14 * pfVar10[0x20];
      fVar26 = fVar24 + fVar29;
      fVar24 = fVar24 - fVar29;
      fVar23 = fVar20 + fVar22;
      fVar21 = (fVar21 * DAT_009ad154 - fVar27 * DAT_009ad158) - fVar19;
      fVar20 = fVar20 - fVar22;
      *pfVar12 = fVar26 + fVar28;
      pfVar12[0x38] = fVar26 - fVar28;
      pfVar12[8] = fVar23 + fVar25;
      pfVar12[0x30] = fVar23 - fVar25;
      pfVar12[0x10] = fVar20 + fVar19;
      pfVar12[0x28] = fVar20 - fVar19;
      pfVar12[0x18] = fVar24 + fVar21;
      pfVar12[0x20] = fVar24 - fVar21;
    }
    pfVar12 = (float *)(pfVar12 + 1);
    lVar9 = lVar9 + 2;
    pfVar10 = (float *)(pfVar10 + 1);
    if (lVar9 == param_3 + 0x12) {
      plVar7 = (long *)(param_4);
      pfVar10 = (float *)(local_100);
      do {
        plVar8 = (long *)(plVar7 + 1);
        fVar20 = pfVar10[5] - pfVar10[3];
        lVar9 = *plVar7 + (param_5 & 0xffffffff);
        fVar24 = pfVar10[5] + pfVar10[3];
        fVar27 = pfVar10[1] - pfVar10[7];
        fVar28 = fVar20 + fVar27;
        fVar30 = pfVar10[2] + pfVar10[6];
        fVar21 = pfVar10[4] + *pfVar10 + fVar6;
        fVar22 = pfVar10[1] + pfVar10[7];
        fVar29 = (pfVar10[2] - pfVar10[6]) * fVar2 - fVar30;
        fVar26 = fVar21 + fVar30;
        fVar31 = fVar22 + fVar24;
        fVar19 = (*pfVar10 + fVar6) - pfVar10[4];
        fVar23 = (fVar28 * fVar4 - fVar20 * fVar3) - fVar31;
        fVar25 = fVar19 + fVar29;
        fVar20 = (fVar22 - fVar24) * fVar2 - fVar23;
        fVar19 = fVar19 - fVar29;
        *(undefined1 *)(*plVar7 + (param_5 & 0xffffffff)) =
             *(undefined1 *)(lVar11 + ((ulong)(uint)(int)(fVar26 + fVar31) & 0x3ff));
        fVar21 = fVar21 - fVar30;
        *(undefined1 *)(lVar9 + 7) =
             *(undefined1 *)(lVar11 + ((ulong)(uint)(int)(fVar26 - fVar31) & 0x3ff));
        fVar22 = (fVar28 * fVar4 - fVar27 * fVar5) - fVar20;
        *(undefined1 *)(lVar9 + 1) =
             *(undefined1 *)(lVar11 + ((ulong)(uint)(int)(fVar25 + fVar23) & 0x3ff));
        *(undefined1 *)(lVar9 + 6) =
             *(undefined1 *)(lVar11 + ((ulong)(uint)(int)(fVar25 - fVar23) & 0x3ff));
        *(undefined1 *)(lVar9 + 2) =
             *(undefined1 *)(lVar11 + ((ulong)(uint)(int)(fVar19 + fVar20) & 0x3ff));
        *(undefined1 *)(lVar9 + 5) =
             *(undefined1 *)(lVar11 + ((ulong)(uint)(int)(fVar19 - fVar20) & 0x3ff));
        *(undefined1 *)(lVar9 + 3) =
             *(undefined1 *)(lVar11 + ((ulong)(uint)(int)(fVar21 + fVar22) & 0x3ff));
        *(undefined1 *)(lVar9 + 4) =
             *(undefined1 *)(lVar11 + ((ulong)(uint)(int)(fVar21 - fVar22) & 0x3ff));
        plVar7 = (long *)(plVar8);
        pfVar10 = (float *)(pfVar10 + 8);
      } while (plVar8 != param_4 + 8);
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_jpeg_idct_float(0x8acde8UL, (void *)static_cast<void (*)(long, long, long, long *, ulong)>(&jpeg_idct_float));
