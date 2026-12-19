#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099ba3c @ 0x99ba3c

undefined8 FUN_0099ba3c(long param_1) LIFT_C_LABEL("FUN_0099ba3c");
undefined8 FUN_0099ba3c(long param_1)

{
  uint uVar1;
  long lVar2;
  long lVar3;
  int iVar4;
  int iVar5;
  long lVar6;
  uint uVar7;
  undefined8 uVar8;
  int iVar9;
  long lVar10;
  int iVar11;
  long lVar12;
  int iVar13;
  long lVar14;
  long lVar15;
  uint uVar16;
  ulong uVar17;
  ulong uVar18;
  long alStack_20 [4];
  
  lVar15 = *(long *)(param_1 + 0x250);
  if (0 < *(int *)(param_1 + 0x1c0)) {
    lVar14 = 0;
    do {
      lVar10 = *(long *)(param_1 + lVar14 * 8 + 0x1c8);
      iVar13 = *(int *)(lVar10 + 0xc);
      lVar10 = lift_icall((void *)(*(long *)(param_1 + 8) + 0x40), param_1,*(undefined8 *)(lVar15 + (long)*(int *)(lVar10 + 4) * 8 + 0x88),
                          iVar13 * *(int *)(param_1 + 0xb0),iVar13,1);
      alStack_20[lVar14] = lVar10;
      iVar13 = (int)lVar14;
      lVar14 = lVar14 + 1;
    } while (iVar13 + 1 < *(int *)(param_1 + 0x1c0));
  }
  uVar7 = *(uint *)(lVar15 + 0x2c);
  uVar18 = (ulong)uVar7;
  iVar13 = *(int *)(lVar15 + 0x30);
  if ((int)uVar7 < iVar13) {
    uVar16 = *(uint *)(lVar15 + 0x28);
    uVar17 = -(ulong)(uVar7 >> 0x1f) & 0xfffffff800000000 | uVar18 << 3;
    uVar7 = *(uint *)(param_1 + 0x1e8);
    do {
      if (uVar16 < uVar7) {
        do {
          iVar13 = *(int *)(param_1 + 0x1c0);
          if (0 < iVar13) {
            lVar14 = 0;
            iVar11 = 0;
            do {
              while( true ) {
                lVar10 = *(long *)(param_1 + lVar14 * 8 + 0x1c8);
                iVar4 = *(int *)(lVar10 + 0x3c);
                iVar5 = *(int *)(lVar10 + 0x38);
                if (0 < iVar4) break;
joined_r0x0099bf5c:
                iVar4 = (int)lVar14;
                lVar14 = lVar14 + 1;
                if (iVar13 <= iVar4 + 1) goto LAB_0099bc20;
              }
              lVar6 = (ulong)(uVar16 * iVar5) * 0x80;
              lVar10 = alStack_20[lVar14];
              if (iVar5 < 1) goto joined_r0x0099bf5c;
              if (iVar5 != 1) {
                if (iVar5 == 2) {
                  lVar12 = lVar15 + (long)iVar11 * 8;
                  lVar2 = *(long *)(lVar10 + uVar17) + lVar6;
                  *(long *)(lVar12 + 0x38) = lVar2;
                  *(long *)(lVar12 + 0x40) = lVar2 + 0x80;
                  if (iVar4 != 1) {
                    lVar10 = lVar10 + uVar17;
                    lVar12 = lVar15 + (long)(iVar11 + 2) * 8;
                    lVar2 = *(long *)(lVar10 + 8) + lVar6;
                    *(long *)(lVar12 + 0x38) = lVar2;
                    *(long *)(lVar12 + 0x40) = lVar2 + 0x80;
                    if (iVar4 != 2) {
                      lVar12 = lVar15 + (long)(iVar11 + 4) * 8;
                      lVar2 = *(long *)(lVar10 + 0x10) + lVar6;
                      *(long *)(lVar12 + 0x38) = lVar2;
                      *(long *)(lVar12 + 0x40) = lVar2 + 0x80;
                      if (iVar4 != 3) {
                        lVar12 = lVar15 + (long)(iVar11 + 6) * 8;
                        lVar2 = *(long *)(lVar10 + 0x18) + lVar6;
                        *(long *)(lVar12 + 0x38) = lVar2;
                        *(long *)(lVar12 + 0x40) = lVar2 + 0x80;
                        if (iVar4 != 4) {
                          lVar12 = lVar15 + (long)(iVar11 + 8) * 8;
                          lVar6 = *(long *)(lVar10 + 0x20) + lVar6;
                          *(long *)(lVar12 + 0x38) = lVar6;
                          *(long *)(lVar12 + 0x40) = lVar6 + 0x80;
                        }
                      }
                    }
                  }
                  iVar11 = iVar11 + (iVar4 + 0x7fffffff) * 2 + 2;
                }
                else {
                  lVar12 = 0;
                  lVar2 = lVar10 + uVar17;
                  if (iVar5 == 3) {
                    lVar12 = lVar15 + (long)iVar11 * 8;
                    lVar10 = *(long *)(lVar10 + uVar17) + lVar6;
                    *(long *)(lVar12 + 0x38) = lVar10;
                    *(long *)(lVar12 + 0x40) = lVar10 + 0x80;
                    *(long *)(lVar12 + 0x48) = lVar10 + 0x100;
                    if (iVar4 != 1) {
                      lVar10 = lVar15 + (long)(iVar11 + 3) * 8;
                      lVar12 = *(long *)(lVar2 + 8) + lVar6;
                      *(long *)(lVar10 + 0x38) = lVar12;
                      *(long *)(lVar10 + 0x40) = lVar12 + 0x80;
                      *(long *)(lVar10 + 0x48) = lVar12 + 0x100;
                      if (iVar4 != 2) {
                        lVar10 = lVar15 + (long)(iVar11 + 6) * 8;
                        lVar12 = *(long *)(lVar2 + 0x10) + lVar6;
                        *(long *)(lVar10 + 0x38) = lVar12;
                        *(long *)(lVar10 + 0x40) = lVar12 + 0x80;
                        *(long *)(lVar10 + 0x48) = lVar12 + 0x100;
                        if (iVar4 != 3) {
                          lVar10 = lVar15 + (long)(iVar11 + 9) * 8;
                          lVar6 = *(long *)(lVar2 + 0x18) + lVar6;
                          *(long *)(lVar10 + 0x38) = lVar6;
                          *(long *)(lVar10 + 0x40) = lVar6 + 0x80;
                          *(long *)(lVar10 + 0x48) = lVar6 + 0x100;
                        }
                      }
                    }
                    iVar4 = iVar4 * 3;
                    goto LAB_0099bddc;
                  }
                  do {
                    while( true ) {
                      lVar10 = lVar15 + (long)iVar11 * 8;
                      iVar9 = iVar11 + 4;
                      lVar3 = *(long *)(lVar2 + lVar12 * 8) + lVar6;
                      *(long *)(lVar10 + 0x38) = lVar3;
                      *(long *)(lVar10 + 0x48) = lVar3 + 0x100;
                      *(long *)(lVar10 + 0x40) = lVar3 + 0x80;
                      *(long *)(lVar10 + 0x50) = lVar3 + 0x180;
                      if (iVar5 != 4) break;
                      lVar12 = lVar12 + 1;
                      iVar11 = iVar9;
                      if (iVar4 <= (int)lVar12) goto joined_r0x0099bf5c;
                    }
                    *(long *)(lVar10 + 0x58) = lVar3 + 0x200;
                    iVar9 = iVar11 + 5;
                    if (iVar5 == 5) {
LAB_0099bcb8:
                      iVar11 = iVar9;
                    }
                    else {
                      *(long *)(lVar10 + 0x60) = lVar3 + 0x280;
                      iVar9 = iVar11 + 6;
                      if (iVar5 == 6) goto LAB_0099bcb8;
                      *(long *)(lVar10 + 0x68) = lVar3 + 0x300;
                      iVar9 = iVar11 + 7;
                      if (iVar5 == 7) goto LAB_0099bcb8;
                      *(long *)(lVar10 + 0x70) = lVar3 + 0x380;
                      iVar9 = iVar11 + 8;
                      if (iVar5 == 8) goto LAB_0099bcb8;
                      *(long *)(lVar10 + 0x78) = lVar3 + 0x400;
                      if (iVar5 == 9) {
                        iVar11 = iVar11 + 9;
                      }
                      else {
                        *(long *)(lVar10 + 0x80) = lVar3 + 0x480;
                        iVar11 = iVar11 + 10;
                      }
                    }
                    lVar12 = lVar12 + 1;
                  } while ((int)lVar12 < iVar4);
                }
                goto joined_r0x0099bf5c;
              }
              *(long *)(lVar15 + (long)iVar11 * 8 + 0x38) = *(long *)(lVar10 + uVar17) + lVar6;
              if (iVar4 != 1) {
                lVar10 = lVar10 + uVar17;
                *(long *)(lVar15 + (long)(iVar11 + 1) * 8 + 0x38) = *(long *)(lVar10 + 8) + lVar6;
                if (iVar4 != 2) {
                  *(long *)(lVar15 + (long)(iVar11 + 2) * 8 + 0x38) =
                       *(long *)(lVar10 + 0x10) + lVar6;
                  if (iVar4 != 3) {
                    *(long *)(lVar15 + (long)(iVar11 + 3) * 8 + 0x38) =
                         *(long *)(lVar10 + 0x18) + lVar6;
                    if (iVar4 != 4) {
                      *(long *)(lVar15 + (long)(iVar11 + 4) * 8 + 0x38) =
                           *(long *)(lVar10 + 0x20) + lVar6;
                      if (iVar4 != 5) {
                        *(long *)(lVar15 + (long)(iVar11 + 5) * 8 + 0x38) =
                             *(long *)(lVar10 + 0x28) + lVar6;
                        if (iVar4 != 6) {
                          *(long *)(lVar15 + (long)(iVar11 + 6) * 8 + 0x38) =
                               *(long *)(lVar10 + 0x30) + lVar6;
                          if (iVar4 != 7) {
                            *(long *)(lVar15 + (long)(iVar11 + 7) * 8 + 0x38) =
                                 *(long *)(lVar10 + 0x38) + lVar6;
                            if (iVar4 != 8) {
                              *(long *)(lVar15 + (long)(iVar11 + 8) * 8 + 0x38) =
                                   *(long *)(lVar10 + 0x40) + lVar6;
                              if (iVar4 != 9) {
                                *(long *)(lVar15 + (long)(iVar11 + 9) * 8 + 0x38) =
                                     *(long *)(lVar10 + 0x48) + lVar6;
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
LAB_0099bddc:
              iVar11 = iVar11 + iVar4;
              lVar14 = lVar14 + 1;
            } while ((int)lVar14 < iVar13);
          }
LAB_0099bc20:
          uVar8 = lift_icall((void *)(*(long *)(param_1 + 0x270) + 8), param_1,lVar15 + 0x38);
          if ((int)uVar8 == 0) {
            *(int *)(lVar15 + 0x2c) = (int)uVar18;
            *(uint *)(lVar15 + 0x28) = uVar16;
            return uVar8;
          }
          uVar7 = *(uint *)(param_1 + 0x1e8);
          uVar16 = uVar16 + 1;
        } while (uVar16 < uVar7);
        iVar13 = *(int *)(lVar15 + 0x30);
      }
      uVar1 = (int)uVar18 + 1;
      uVar18 = (ulong)uVar1;
      *(undefined4 *)(lVar15 + 0x28) = 0;
      uVar17 = uVar17 + 8;
      uVar16 = 0;
    } while ((int)uVar1 < iVar13);
  }
  uVar7 = *(int *)(param_1 + 0xb0) + 1;
  *(uint *)(param_1 + 0xb0) = uVar7;
  if (*(uint *)(param_1 + 0x1b0) <= uVar7) {
    lift_icall((void *)(*(long *)(param_1 + 0x260) + 0x18), param_1);
    return 4;
  }
  lVar15 = *(long *)(param_1 + 0x250);
  if (*(int *)(param_1 + 0x1c0) < 2) {
    if (uVar7 < *(uint *)(param_1 + 0x1b0) - 1) {
      *(undefined4 *)(lVar15 + 0x30) = *(undefined4 *)(*(long *)(param_1 + 0x1c8) + 0xc);
    }
    else {
      *(undefined4 *)(lVar15 + 0x30) = *(undefined4 *)(*(long *)(param_1 + 0x1c8) + 0x4c);
    }
  }
  else {
    *(undefined4 *)(lVar15 + 0x30) = 1;
  }
  *(undefined4 *)(lVar15 + 0x28) = 0;
  *(undefined4 *)(lVar15 + 0x2c) = 0;
  return 3;
}


static lift_fn_register lift_reg_FUN_0099ba3c(0x89ba3cUL, (void *)static_cast<undefined8 (*)(long)>(&FUN_0099ba3c));
