#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// adler32 @ 0x9b50f0

ulong lift_c_adler32(ulong param_1,byte *param_2,uint param_3) LIFT_C_LABEL("adler32");
ulong lift_c_adler32(ulong param_1,byte *param_2,uint param_3)

{
  long lVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  byte *pbVar17;
  byte *pbVar16;
  ulong uVar18;
  
  uVar18 = param_1 >> 0x10 & 0xffff;
  param_1 = param_1 & 0xffff;
  if (param_3 == 1) {
    param_1 = param_1 + *param_2;
    if (0xfff0 < param_1) {
      param_1 = param_1 - 0xfff1;
    }
    uVar18 = param_1 + uVar18;
    if (0xfff0 < uVar18) {
      uVar18 = uVar18 - 0xfff1;
    }
    return param_1 | uVar18 << 0x10;
  }
  if (param_2 == (byte *)0x0) {
    return 1;
  }
  if (param_3 < 0x10) {
    if (param_3 != 0) {
      param_1 = param_1 + *param_2;
      uVar18 = uVar18 + param_1;
      if (param_3 != 1) {
        param_1 = param_1 + param_2[1];
        uVar18 = uVar18 + param_1;
        if (param_3 != 2) {
          param_1 = param_1 + param_2[2];
          uVar18 = uVar18 + param_1;
          if (param_3 != 3) {
            param_1 = param_1 + param_2[3];
            uVar18 = uVar18 + param_1;
            if (param_3 != 4) {
              param_1 = param_1 + param_2[4];
              uVar18 = uVar18 + param_1;
              if (param_3 != 5) {
                param_1 = param_1 + param_2[5];
                uVar18 = uVar18 + param_1;
                if (param_3 != 6) {
                  param_1 = param_1 + param_2[6];
                  uVar18 = uVar18 + param_1;
                  if (param_3 != 7) {
                    param_1 = param_1 + param_2[7];
                    uVar18 = uVar18 + param_1;
                    if (param_3 != 8) {
                      param_1 = param_1 + param_2[8];
                      uVar18 = uVar18 + param_1;
                      if (param_3 != 9) {
                        param_1 = param_1 + param_2[9];
                        uVar18 = uVar18 + param_1;
                        if (param_3 != 10) {
                          param_1 = param_1 + param_2[10];
                          uVar18 = uVar18 + param_1;
                          if (param_3 != 0xb) {
                            param_1 = param_1 + param_2[0xb];
                            uVar18 = uVar18 + param_1;
                            if (param_3 != 0xc) {
                              param_1 = param_1 + param_2[0xc];
                              uVar18 = uVar18 + param_1;
                              if (param_3 != 0xd) {
                                param_1 = param_1 + param_2[0xd];
                                uVar18 = uVar18 + param_1;
                                if (param_3 != 0xe) {
                                  param_1 = param_1 + param_2[0xe];
                                  uVar18 = uVar18 + param_1;
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    if (0xfff0 < param_1) {
      param_1 = param_1 - 0xfff1;
    }
    return param_1 | (uVar18 % 0xfff1) * 0x10000;
  }
  pbVar17 = (byte *)(param_2);
  if (param_3 < 0x15b0) {
LAB_009b53e0:
    param_2 = pbVar17 + ((ulong)(param_3 - 0x10) & 0xfffffff0) + 0x10;
    do {
      pbVar16 = (byte *)(pbVar17 + 0x10);
      lVar1 = param_1 + *pbVar17;
      lVar2 = lVar1 + (ulong)pbVar17[1];
      lVar3 = lVar2 + (ulong)pbVar17[2];
      lVar4 = lVar3 + (ulong)pbVar17[3];
      lVar5 = lVar4 + (ulong)pbVar17[4];
      lVar6 = lVar5 + (ulong)pbVar17[5];
      lVar7 = lVar6 + (ulong)pbVar17[6];
      lVar8 = lVar7 + (ulong)pbVar17[7];
      lVar9 = lVar8 + (ulong)pbVar17[8];
      lVar10 = lVar9 + (ulong)pbVar17[9];
      lVar11 = lVar10 + (ulong)pbVar17[10];
      lVar12 = lVar11 + (ulong)pbVar17[0xb];
      lVar13 = lVar12 + (ulong)pbVar17[0xc];
      lVar14 = lVar13 + (ulong)pbVar17[0xd];
      lVar15 = lVar14 + (ulong)pbVar17[0xe];
      param_1 = lVar15 + (ulong)pbVar17[0xf];
      uVar18 = uVar18 + lVar2 + lVar1 + lVar3 + lVar4 + lVar5 + lVar6 + lVar7 + lVar8 + lVar9 +
                        lVar10 + lVar11 + lVar12 + lVar13 + lVar14 + lVar15 + param_1;
      pbVar17 = (byte *)(pbVar16);
    } while (pbVar16 != param_2);
    param_3 = param_3 & 0xf;
    if (param_3 != 0) goto LAB_009b54c8;
  }
  else {
    do {
      param_3 = param_3 - 0x15b0;
      pbVar17 = (byte *)(param_2 + 0x15b0);
      pbVar16 = (byte *)(param_2);
      do {
        param_2 = pbVar16 + 0x10;
        lVar1 = param_1 + *pbVar16;
        lVar2 = lVar1 + (ulong)pbVar16[1];
        lVar3 = lVar2 + (ulong)pbVar16[2];
        lVar4 = lVar3 + (ulong)pbVar16[3];
        lVar5 = lVar4 + (ulong)pbVar16[4];
        lVar6 = lVar5 + (ulong)pbVar16[5];
        lVar7 = lVar6 + (ulong)pbVar16[6];
        lVar8 = lVar7 + (ulong)pbVar16[7];
        lVar9 = lVar8 + (ulong)pbVar16[8];
        lVar10 = lVar9 + (ulong)pbVar16[9];
        lVar11 = lVar10 + (ulong)pbVar16[10];
        lVar12 = lVar11 + (ulong)pbVar16[0xb];
        lVar13 = lVar12 + (ulong)pbVar16[0xc];
        lVar14 = lVar13 + (ulong)pbVar16[0xd];
        lVar15 = lVar14 + (ulong)pbVar16[0xe];
        param_1 = lVar15 + (ulong)pbVar16[0xf];
        uVar18 = uVar18 + lVar2 + lVar1 + lVar3 + lVar4 + lVar5 + lVar6 + lVar7 + lVar8 + lVar9 +
                          lVar10 + lVar11 + lVar12 + lVar13 + lVar14 + lVar15 + param_1;
        pbVar16 = (byte *)(param_2);
      } while (param_2 != pbVar17);
      param_1 = param_1 % 0xfff1;
      uVar18 = uVar18 % 0xfff1;
    } while (0x15af < param_3);
    if (param_3 == 0) goto LAB_009b5544;
    if (0xf < param_3) goto LAB_009b53e0;
LAB_009b54c8:
    pbVar17 = (byte *)(param_2);
    do {
      pbVar16 = (byte *)(pbVar17 + 1);
      param_1 = param_1 + *pbVar17;
      uVar18 = uVar18 + param_1;
      pbVar17 = (byte *)(pbVar16);
    } while (pbVar16 != param_2 + (ulong)(param_3 - 1) + 1);
  }
  param_1 = param_1 % 0xfff1;
  uVar18 = uVar18 % 0xfff1;
LAB_009b5544:
  return param_1 | uVar18 << 0x10;
}

static lift_fn_register lift_reg_lift_c_adler32_8b50f0(0x8b50f0UL, (void *)static_cast<ulong (*)(ulong, byte *, uint)>(&lift_c_adler32));
