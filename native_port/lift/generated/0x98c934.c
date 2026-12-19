#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098c934 @ 0x98c934

void FUN_0098c934(long param_1) LIFT_C_LABEL("FUN_0098c934");
void FUN_0098c934(long param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  int iVar7;
  int iVar8;
  long lVar9;
  long lVar10;
  int iVar11;
  long lVar12;
  undefined4 uVar13;
  ulong uVar14;
  long lVar15;
  undefined1 *puVar16;
  code *pcVar17;
  long lVar18;
  int iVar19;
  int *piVar20;
  int iVar21;
  long lVar22;
  int iVar23;
  
  iVar19 = *(int *)(param_1 + 0x70);
  lVar22 = *(long *)(param_1 + 0x290);
  uVar13 = 0x2fe;
  if (iVar19 != 1) {
    uVar13 = 0x100;
  }
  pcVar17 = (code *)(*(void **)(*(long *)(param_1 + 8) + 0x10));
  uVar4 = *(undefined4 *)(param_1 + 0x90);
  *(uint *)(lVar22 + 0x38) = (uint)(iVar19 == 1);
  iVar23 = 0x1fe;
  if (iVar19 != 1) {
    iVar23 = 0;
  }
  lVar9 = lift_fcall((unsigned long)((unsigned long)pcVar17), param_1,1,uVar13,uVar4);
  iVar19 = *(int *)(param_1 + 0x90);
  *(long *)(lVar22 + 0x30) = lVar9;
  if (0 < iVar19) {
    piVar20 = (int *)(lVar22 + 0x3c);
    lVar18 = 0;
    iVar19 = 0;
    iVar21 = *(int *)(lVar22 + 0x28);
    while( true ) {
      iVar8 = *piVar20;
      iVar7 = 0;
      if (iVar8 != 0) {
        iVar7 = iVar21 / iVar8;
      }
      if (iVar23 != 0) {
        *(long *)(lVar9 + lVar18) = *(long *)(lVar9 + lVar18) + 0xff;
        lVar9 = *(long *)(lVar22 + 0x30);
      }
      iVar8 = iVar8 + -1;
      puVar16 = (undefined1 *)(*(undefined1 **)(lVar9 + lVar18));
      lVar9 = 0;
      lVar15 = (long)(iVar8 * 2);
      iVar21 = 0;
      lVar10 = 0;
      if (lVar15 != 0) {
        lVar10 = ((long)iVar8 + 0xff) / lVar15;
      }
      do {
        if ((int)lVar10 < (int)lVar9) {
          lVar12 = (long)iVar8 + ((long)iVar21 + 1) * 0x1fe + 0xff;
          do {
            lVar10 = 0;
            if (lVar15 != 0) {
              lVar10 = lVar12 / lVar15;
            }
            iVar21 = iVar21 + 1;
            lVar12 = lVar12 + 0x1fe;
          } while ((int)lVar10 < (int)lVar9);
        }
        puVar16[lVar9] = (char)iVar7 * (char)iVar21;
        lVar9 = lVar9 + 1;
      } while (lVar9 != 0x100);
      if (iVar23 != 0) {
        uVar3 = (uint)(ulong)puVar16 & 0xf;
        if (((ulong)puVar16 & 0xf) == 0) {
          iVar8 = 1;
          uVar14 = 0;
          iVar11 = 0xff;
          iVar21 = 0xff;
        }
        else {
          uVar5 = *puVar16;
          uVar6 = puVar16[0xff];
          puVar16[-1] = uVar5;
          puVar16[0x100] = uVar6;
          if (uVar3 == 1) {
            iVar11 = 0xfe;
            iVar8 = 2;
          }
          else {
            puVar16[-2] = uVar5;
            puVar16[0x101] = uVar6;
            if (uVar3 == 2) {
              iVar11 = 0xfd;
              iVar8 = 3;
            }
            else {
              puVar16[-3] = uVar5;
              puVar16[0x102] = uVar6;
              if (uVar3 == 3) {
                iVar11 = 0xfc;
                iVar8 = 4;
              }
              else {
                puVar16[-4] = uVar5;
                puVar16[0x103] = uVar6;
                if (uVar3 == 4) {
                  iVar11 = 0xfb;
                  iVar8 = 5;
                }
                else {
                  puVar16[-5] = uVar5;
                  puVar16[0x104] = uVar6;
                  if (uVar3 == 5) {
                    iVar11 = 0xfa;
                    iVar8 = 6;
                  }
                  else {
                    puVar16[-6] = uVar5;
                    puVar16[0x105] = uVar6;
                    if (uVar3 == 6) {
                      iVar11 = 0xf9;
                      iVar8 = 7;
                    }
                    else {
                      puVar16[-7] = uVar5;
                      puVar16[0x106] = uVar6;
                      if (uVar3 == 7) {
                        iVar11 = 0xf8;
                        iVar8 = 8;
                      }
                      else {
                        puVar16[-8] = uVar5;
                        puVar16[0x107] = uVar6;
                        if (uVar3 == 8) {
                          iVar11 = 0xf7;
                          iVar8 = 9;
                        }
                        else {
                          puVar16[-9] = uVar5;
                          puVar16[0x108] = uVar6;
                          if (uVar3 == 9) {
                            iVar11 = 0xf6;
                            iVar8 = 10;
                          }
                          else {
                            puVar16[-10] = uVar5;
                            puVar16[0x109] = uVar6;
                            if (uVar3 == 10) {
                              iVar11 = 0xf5;
                              iVar8 = 0xb;
                            }
                            else {
                              puVar16[-0xb] = uVar5;
                              puVar16[0x10a] = uVar6;
                              if (uVar3 == 0xb) {
                                iVar11 = 0xf4;
                                iVar8 = 0xc;
                              }
                              else {
                                puVar16[-0xc] = uVar5;
                                puVar16[0x10b] = uVar6;
                                if (uVar3 == 0xc) {
                                  iVar11 = 0xf3;
                                  iVar8 = 0xd;
                                }
                                else {
                                  puVar16[-0xd] = uVar5;
                                  puVar16[0x10c] = uVar6;
                                  if (uVar3 == 0xd) {
                                    iVar11 = 0xf2;
                                    iVar8 = 0xe;
                                  }
                                  else {
                                    puVar16[-0xe] = uVar5;
                                    puVar16[0x10d] = uVar6;
                                    if (uVar3 == 0xf) {
                                      puVar16[-0xf] = uVar5;
                                      iVar11 = 0xf0;
                                      puVar16[0x10e] = uVar6;
                                      iVar8 = 0x10;
                                    }
                                    else {
                                      iVar11 = 0xf1;
                                      iVar8 = 0xf;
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
          uVar14 = (ulong)uVar3;
          iVar21 = 0xff - uVar3;
        }
        uVar5 = puVar16[0xff];
        uVar6 = *puVar16;
        puVar1 = (undefined8 *)(puVar16 + (-0x10 - uVar14));
        puVar2 = (undefined8 *)(puVar16 + uVar14 + 0x100);
        puVar1[1] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        *puVar1 = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[1] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        *puVar2 = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-1] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-2] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[3] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[2] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-3] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-4] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[5] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[4] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-5] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-6] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[7] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[6] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-7] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-8] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[9] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[8] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-9] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-10] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0xb] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[10] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0xb] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0xc] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0xd] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0xc] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0xd] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0xe] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0xf] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0xe] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0xf] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0x10] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0x11] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0x10] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0x11] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0x12] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0x13] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0x12] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0x13] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0x14] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0x15] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0x14] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0x15] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0x16] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0x17] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0x16] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0x17] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0x18] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0x19] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0x18] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0x19] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0x1a] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0x1b] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0x1a] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar1[-0x1b] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar1[-0x1c] =
             CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,CONCAT12(
                                                  uVar6,CONCAT11(uVar6,uVar6)))))));
        puVar2[0x1d] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        puVar2[0x1c] = CONCAT17(uVar5,CONCAT16(uVar5,CONCAT15(uVar5,CONCAT14(uVar5,CONCAT13(uVar5,
                                                  CONCAT12(uVar5,CONCAT11(uVar5,uVar5)))))));
        if (iVar21 != 0xf0) {
          puVar16[-(iVar8 + 0xf0)] = *puVar16;
          puVar16[iVar8 + 0x1ef] = puVar16[0xff];
          if (iVar11 != 0xf1) {
            puVar16[-(iVar8 + 0xf1)] = *puVar16;
            puVar16[iVar8 + 0x1f0] = puVar16[0xff];
            if (iVar11 != 0xf2) {
              puVar16[-(iVar8 + 0xf2)] = *puVar16;
              puVar16[iVar8 + 0x1f1] = puVar16[0xff];
              if (iVar11 != 0xf3) {
                puVar16[-(iVar8 + 0xf3)] = *puVar16;
                puVar16[iVar8 + 0x1f2] = puVar16[0xff];
                if (iVar11 != 0xf4) {
                  puVar16[-(iVar8 + 0xf4)] = *puVar16;
                  puVar16[iVar8 + 499] = puVar16[0xff];
                  if (iVar11 != 0xf5) {
                    puVar16[-(iVar8 + 0xf5)] = *puVar16;
                    puVar16[iVar8 + 500] = puVar16[0xff];
                    if (iVar11 != 0xf6) {
                      puVar16[-(iVar8 + 0xf6)] = *puVar16;
                      puVar16[iVar8 + 0x1f5] = puVar16[0xff];
                      if (iVar11 != 0xf7) {
                        puVar16[-(iVar8 + 0xf7)] = *puVar16;
                        puVar16[iVar8 + 0x1f6] = puVar16[0xff];
                        if (iVar11 != 0xf8) {
                          puVar16[-(iVar8 + 0xf8)] = *puVar16;
                          puVar16[iVar8 + 0x1f7] = puVar16[0xff];
                          if (iVar11 != 0xf9) {
                            puVar16[-(iVar8 + 0xf9)] = *puVar16;
                            puVar16[iVar8 + 0x1f8] = puVar16[0xff];
                            if (iVar11 != 0xfa) {
                              puVar16[-(iVar8 + 0xfa)] = *puVar16;
                              puVar16[iVar8 + 0x1f9] = puVar16[0xff];
                              if (iVar11 != 0xfb) {
                                puVar16[-(iVar8 + 0xfb)] = *puVar16;
                                puVar16[iVar8 + 0x1fa] = puVar16[0xff];
                                if (iVar11 != 0xfc) {
                                  puVar16[-(iVar8 + 0xfc)] = *puVar16;
                                  puVar16[iVar8 + 0x1fb] = puVar16[0xff];
                                  if (iVar11 != 0xfd) {
                                    puVar16[-(iVar8 + 0xfd)] = *puVar16;
                                    puVar16[iVar8 + 0x1fc] = puVar16[0xff];
                                    if (iVar11 != 0xfe) {
                                      puVar16[-(iVar8 + 0xfe)] = *puVar16;
                                      puVar16[iVar8 + 0x1fd] = puVar16[0xff];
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
      }
      iVar19 = iVar19 + 1;
      piVar20 = (int *)(piVar20 + 1);
      lVar18 = lVar18 + 8;
      if (*(int *)(param_1 + 0x90) <= iVar19) break;
      lVar9 = *(long *)(lVar22 + 0x30);
      iVar21 = iVar7;
    }
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098c934(0x88c934UL, (void *)static_cast<void (*)(long)>(&FUN_0098c934));
