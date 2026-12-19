#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_invert @ 0x96f024

void lift_c_png_do_invert(long param_1,byte *param_2) LIFT_C_LABEL("png_do_invert");
void lift_c_png_do_invert(long param_1,byte *param_2)

{
  ulong uVar1;
  byte *pbVar2;
  ulong uVar3;
  ulong uVar4;
  byte *pbVar5;
  ulong uVar6;
  ulong uVar7;
  long lVar8;
  byte *pbVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  
  if (*(char *)(param_1 + 0x10) != '\0') {
    if (*(short *)(param_1 + 0x10) == 0x804) {
      uVar7 = *(ulong *)(param_1 + 8);
      if (uVar7 == 0) {
        return;
      }
      uVar3 = 0;
      do {
        param_2[uVar3] = ~param_2[uVar3];
        uVar3 = uVar3 + 2;
      } while (uVar3 < uVar7);
      return;
    }
    if (*(short *)(param_1 + 0x10) != 0x1004) {
      return;
    }
    uVar7 = *(ulong *)(param_1 + 8);
    if (uVar7 == 0) {
      return;
    }
    pbVar2 = (byte *)(param_2);
    do {
      pbVar5 = (byte *)(pbVar2 + 4);
      *pbVar2 = ~*pbVar2;
      pbVar2[1] = ~pbVar2[1];
      pbVar2 = (byte *)(pbVar5);
    } while ((ulong)((long)pbVar5 - (long)param_2) < uVar7);
    return;
  }
  uVar7 = *(ulong *)(param_1 + 8);
  if (uVar7 == 0) {
    return;
  }
  uVar3 = -(long)param_2 & 0xfU;
  if (uVar7 < (-(long)param_2 & 0xfU)) {
    uVar3 = uVar7;
  }
  if (uVar7 < 0x11) {
    uVar3 = uVar7;
  }
  else {
    uVar6 = 0;
    pbVar2 = (byte *)(param_2);
    if (uVar3 == 0) goto LAB_0096f1d4;
  }
  pbVar2 = (byte *)(param_2 + 1);
  *param_2 = ~*param_2;
  uVar6 = uVar3;
  if (uVar3 != 1) {
    pbVar2 = (byte *)(param_2 + 2);
    param_2[1] = ~param_2[1];
    if (uVar3 != 2) {
      pbVar2 = (byte *)(param_2 + 3);
      param_2[2] = ~param_2[2];
      if (uVar3 != 3) {
        pbVar2 = (byte *)(param_2 + 4);
        param_2[3] = ~param_2[3];
        if (uVar3 != 4) {
          pbVar2 = (byte *)(param_2 + 5);
          param_2[4] = ~param_2[4];
          if (uVar3 != 5) {
            pbVar2 = (byte *)(param_2 + 6);
            param_2[5] = ~param_2[5];
            if (uVar3 != 6) {
              pbVar2 = (byte *)(param_2 + 7);
              param_2[6] = ~param_2[6];
              if (uVar3 != 7) {
                pbVar2 = (byte *)(param_2 + 8);
                param_2[7] = ~param_2[7];
                if (uVar3 != 8) {
                  pbVar2 = (byte *)(param_2 + 9);
                  param_2[8] = ~param_2[8];
                  if (uVar3 != 9) {
                    pbVar2 = (byte *)(param_2 + 10);
                    param_2[9] = ~param_2[9];
                    if (uVar3 == 10) {
                      uVar6 = 10;
                    }
                    else {
                      pbVar2 = (byte *)(param_2 + 0xb);
                      param_2[10] = ~param_2[10];
                      if (uVar3 != 0xb) {
                        pbVar2 = (byte *)(param_2 + 0xc);
                        param_2[0xb] = ~param_2[0xb];
                        if (uVar3 != 0xc) {
                          pbVar2 = (byte *)(param_2 + 0xd);
                          param_2[0xc] = ~param_2[0xc];
                          if (uVar3 != 0xd) {
                            pbVar2 = (byte *)(param_2 + 0xe);
                            param_2[0xd] = ~param_2[0xd];
                            if (uVar3 != 0xe) {
                              pbVar2 = (byte *)(param_2 + 0xf);
                              param_2[0xe] = ~param_2[0xe];
                              if (uVar3 == 0x10) {
                                pbVar2 = (byte *)(param_2 + 0x10);
                                param_2[0xf] = ~param_2[0xf];
                              }
                              else {
                                uVar6 = 0xf;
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
  if (uVar3 == uVar7) {
    return;
  }
LAB_0096f1d4:
  uVar1 = ((uVar7 - uVar3) - 0x10 >> 4) + 1;
  lVar8 = uVar1 * 0x10;
  if (0xe < (uVar7 - 1) - uVar3) {
    uVar4 = 0;
    pbVar5 = (byte *)(param_2 + uVar3);
    pbVar9 = (byte *)(param_2 + uVar3);
    do {
      uVar11 = *(undefined8 *)(pbVar5 + 8);
      uVar10 = *(undefined8 *)pbVar5;
      uVar4 = uVar4 + 1;
      *(ulong *)(pbVar9 + 8) =
           CONCAT17(~(byte)((ulong)uVar11 >> 0x38),
                    CONCAT16(~(byte)((ulong)uVar11 >> 0x30),
                             CONCAT15(~(byte)((ulong)uVar11 >> 0x28),
                                      CONCAT14(~(byte)((ulong)uVar11 >> 0x20),
                                               CONCAT13(~(byte)((ulong)uVar11 >> 0x18),
                                                        CONCAT12(~(byte)((ulong)uVar11 >> 0x10),
                                                                 CONCAT11(~(byte)((ulong)uVar11 >> 8
                                                                                 ),~(byte)uVar11))))
                                     )));
      *(ulong *)pbVar9 =
           CONCAT17(~(byte)((ulong)uVar10 >> 0x38),
                    CONCAT16(~(byte)((ulong)uVar10 >> 0x30),
                             CONCAT15(~(byte)((ulong)uVar10 >> 0x28),
                                      CONCAT14(~(byte)((ulong)uVar10 >> 0x20),
                                               CONCAT13(~(byte)((ulong)uVar10 >> 0x18),
                                                        CONCAT12(~(byte)((ulong)uVar10 >> 0x10),
                                                                 CONCAT11(~(byte)((ulong)uVar10 >> 8
                                                                                 ),~(byte)uVar10))))
                                     )));
      pbVar5 = (byte *)(pbVar5 + 0x10);
      pbVar9 = (byte *)(pbVar9 + 0x10);
    } while (uVar4 < uVar1);
    pbVar2 = (byte *)(pbVar2 + lVar8);
    uVar6 = uVar6 + lVar8;
    if (uVar7 - uVar3 == lVar8) {
      return;
    }
  }
  *pbVar2 = ~*pbVar2;
  if (((((uVar6 + 1 < uVar7) && (pbVar2[1] = ~pbVar2[1], uVar6 + 2 < uVar7)) &&
       (pbVar2[2] = ~pbVar2[2], uVar6 + 3 < uVar7)) &&
      ((((pbVar2[3] = ~pbVar2[3], uVar6 + 4 < uVar7 && (pbVar2[4] = ~pbVar2[4], uVar6 + 5 < uVar7))
        && ((pbVar2[5] = ~pbVar2[5], uVar6 + 6 < uVar7 &&
            ((pbVar2[6] = ~pbVar2[6], uVar6 + 7 < uVar7 &&
             (pbVar2[7] = ~pbVar2[7], uVar6 + 8 < uVar7)))))) &&
       (pbVar2[8] = ~pbVar2[8], uVar6 + 9 < uVar7)))) &&
     ((((pbVar2[9] = ~pbVar2[9], uVar6 + 10 < uVar7 &&
        (pbVar2[10] = ~pbVar2[10], uVar6 + 0xb < uVar7)) &&
       (pbVar2[0xb] = ~pbVar2[0xb], uVar6 + 0xc < uVar7)) &&
      ((pbVar2[0xc] = ~pbVar2[0xc], uVar6 + 0xd < uVar7 &&
       (pbVar2[0xd] = ~pbVar2[0xd], uVar6 + 0xe < uVar7)))))) {
    pbVar2[0xe] = ~pbVar2[0xe];
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_do_invert_86f024(0x86f024UL, (void *)static_cast<void (*)(long, byte *)>(&lift_c_png_do_invert));
