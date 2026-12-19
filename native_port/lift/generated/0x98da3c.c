#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0098c934(long param_1) LIFT_C_LABEL("FUN_0098c934");
// jinit_1pass_quantizer @ 0x98da3c

void lift_c_jinit_1pass_quantizer(long *param_1) LIFT_C_LABEL("jinit_1pass_quantizer");
void lift_c_jinit_1pass_quantizer(long *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined1 uVar3;
  bool bVar4;
  int iVar5;
  undefined8 *puVar6;
  ulong uVar7;
  undefined8 uVar8;
  long lVar9;
  long lVar10;
  uint uVar11;
  uint uVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  uint uVar16;
  ulong uVar17;
  long lVar18;
  int *piVar19;
  long lVar20;
  uint uVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  
  puVar6 = (undefined8 *)lift_icall((void *)(param_1[1]), param_1,1,0x98);
  param_1[0x52] = (long)puVar6;
  lVar9 = param_1[0x12];
  *puVar6 = (undefined8)(lift_code_addr(LAB_0098d18c));
  puVar6[2] = (undefined8)(lift_code_addr(LAB_0098d164));
  puVar6[0xe] = (undefined8)(0);
  puVar6[10] = (undefined8)(0);
  puVar6[3] = (undefined8)(lift_code_addr(LAB_0098d168));
  if (4 < (int)lVar9) {
    lVar9 = *param_1;
    *(undefined4 *)(lVar9 + 0x2c) = 4;
    *(undefined4 *)(lVar9 + 0x28) = 0x39;
    lift_icall((void *)(*param_1), param_1);
  }
  iVar5 = (int)param_1[0xf];
  if (0x100 < iVar5) {
    lVar9 = *param_1;
    *(undefined4 *)(lVar9 + 0x2c) = 0x100;
    *(undefined4 *)(lVar9 + 0x28) = 0x3b;
    lift_icall((void *)(*param_1), param_1);
    iVar5 = (int)param_1[0xf];
  }
  lVar18 = param_1[0x52];
  lVar20 = (long)iVar5;
  uVar2 = *(uint *)(param_1 + 0x12);
  lVar9 = 2;
  piVar19 = (int *)(lVar18 + 0x3c);
  uVar21 = 1;
  while( true ) {
    lVar14 = lVar9;
    if (1 < (int)uVar2) {
      uVar12 = 1;
      do {
        uVar12 = uVar12 + 1;
        lVar14 = lVar14 * lVar9;
      } while (uVar12 != uVar2);
    }
    lVar9 = lVar9 + 1;
    if (lVar20 < lVar14) break;
    uVar21 = uVar21 + 1;
  }
  if (uVar21 == 1) {
    lVar9 = *param_1;
    *(int *)(lVar9 + 0x2c) = (int)lVar14;
    *(undefined4 *)(lVar9 + 0x28) = 0x3a;
    lift_icall((void *)(*param_1), param_1);
  }
  if ((int)uVar2 < 1) {
    uVar17 = 1;
    goto LAB_0098dcd4;
  }
  uVar12 = -((uint)((ulong)piVar19 >> 2) & 3) & 3;
  if (uVar2 < uVar12) {
    uVar12 = uVar2;
  }
  if ((int)uVar2 < 0xb) {
    uVar12 = uVar2;
LAB_0098db80:
    *(uint *)(lVar18 + 0x3c) = uVar21;
    if (uVar12 == 1) {
      uVar17 = (ulong)uVar21;
      uVar7 = 1;
    }
    else {
      *(uint *)(lVar18 + 0x40) = uVar21;
      uVar17 = (ulong)(uVar21 * uVar21);
      if (uVar12 != 2) {
        *(uint *)(lVar18 + 0x44) = uVar21;
        uVar16 = uVar21 * uVar21 * uVar21;
        uVar17 = (ulong)uVar16;
        if (uVar12 != 3) {
          *(uint *)(lVar18 + 0x48) = uVar21;
          uVar16 = uVar16 * uVar21;
          uVar17 = (ulong)uVar16;
          if (uVar12 != 4) {
            *(uint *)(lVar18 + 0x4c) = uVar21;
            uVar16 = uVar16 * uVar21;
            uVar17 = (ulong)uVar16;
            if (uVar12 != 5) {
              *(uint *)(lVar18 + 0x50) = uVar21;
              uVar16 = uVar16 * uVar21;
              uVar17 = (ulong)uVar16;
              if (uVar12 != 6) {
                *(uint *)(lVar18 + 0x54) = uVar21;
                uVar16 = uVar16 * uVar21;
                uVar17 = (ulong)uVar16;
                if (uVar12 != 7) {
                  *(uint *)(lVar18 + 0x58) = uVar21;
                  uVar16 = uVar16 * uVar21;
                  uVar17 = (ulong)uVar16;
                  if (uVar12 != 8) {
                    *(uint *)(lVar18 + 0x5c) = uVar21;
                    uVar16 = uVar16 * uVar21;
                    uVar17 = (ulong)uVar16;
                    if (uVar12 == 10) {
                      uVar17 = (ulong)(uVar16 * uVar21);
                      *(uint *)(lVar18 + 0x60) = uVar21;
                      uVar7 = 10;
                    }
                    else {
                      uVar7 = 9;
                    }
                    goto LAB_0098dc18;
                  }
                }
              }
            }
          }
        }
      }
      uVar7 = (ulong)uVar12;
    }
LAB_0098dc18:
    uVar16 = (uint)uVar17;
    if (uVar2 == uVar12) goto LAB_0098dcd4;
  }
  else {
    if (uVar12 != 0) goto LAB_0098db80;
    uVar16 = 1;
    uVar7 = 0;
  }
  uVar1 = ((uVar2 - uVar12) - 4 >> 2) + 1;
  iVar5 = uVar1 * 4;
  if (2 < (uVar2 - 1) - uVar12) {
    iVar22 = 1;
    iVar23 = 1;
    iVar24 = 1;
    iVar25 = 1;
    uVar11 = 0;
    puVar6 = (undefined8 *)(lVar18 + ((ulong)uVar12 + 0xf) * 4);
    do {
      puVar6[1] = (undefined8)(CONCAT44(uVar21,uVar21));
      *puVar6 = (undefined8)(CONCAT44(uVar21,uVar21));
      uVar11 = uVar11 + 1;
      iVar22 = iVar22 * uVar21;
      iVar23 = iVar23 * uVar21;
      iVar24 = iVar24 * uVar21;
      iVar25 = iVar25 * uVar21;
      puVar6 = (undefined8 *)(puVar6 + 2);
    } while (uVar11 < uVar1);
    uVar7 = (ulong)(uint)((int)uVar7 + iVar5);
    uVar16 = uVar16 * iVar25 * iVar24 * iVar23 * iVar22;
    uVar17 = (ulong)uVar16;
    if (iVar5 == uVar2 - uVar12) goto LAB_0098dcd4;
  }
  iVar5 = (int)uVar7;
  piVar19[iVar5] = uVar21;
  uVar7 = -(uVar7 >> 0x1f) & 0xfffffffc00000000 | uVar7 << 2;
  uVar17 = (ulong)(uVar16 * uVar21);
  if (iVar5 + 1 < (int)uVar2) {
    uVar12 = uVar16 * uVar21 * uVar21;
    uVar17 = (ulong)uVar12;
    *(uint *)((long)piVar19 + uVar7 + 4) = uVar21;
    if (iVar5 + 2 < (int)uVar2) {
      uVar17 = (ulong)(uVar12 * uVar21);
      *(uint *)((long)piVar19 + uVar7 + 8) = uVar21;
    }
  }
LAB_0098dcd4:
  do {
    iVar5 = (int)uVar17;
    if ((int)uVar2 < 1) {
LAB_0098dd28:
      lVar20 = *param_1;
      lVar9 = param_1[0x12];
      *(int *)(lVar20 + 0x2c) = iVar5;
      if ((int)lVar9 == 3) {
        *(undefined4 *)(lVar20 + 0x30) = *(undefined4 *)(lVar18 + 0x3c);
        *(undefined4 *)(lVar20 + 0x34) = *(undefined4 *)(lVar18 + 0x40);
        *(undefined4 *)(lVar20 + 0x38) = *(undefined4 *)(lVar18 + 0x44);
        *(undefined4 *)(lVar20 + 0x28) = 0x60;
        lift_icall((void *)(lVar20 + 8), param_1,1);
      }
      else {
        *(undefined4 *)(lVar20 + 0x28) = 0x61;
        lift_icall((void *)(*param_1 + 8), (void *)param_1);
      }
      lVar9 = lift_icall((void *)(param_1[1] + 0x10), param_1,1,iVar5,(long)param_1[0x12]);
      iVar22 = (int)param_1[0x12];
      if (0 < iVar22) {
        lVar20 = 0;
        iVar23 = iVar5;
        do {
          iVar24 = *piVar19;
          iVar25 = 0;
          if (iVar24 != 0) {
            iVar25 = iVar23 / iVar24;
          }
          if (0 < iVar24) {
            uVar2 = iVar24 - 1;
            lVar15 = 0;
            iVar22 = 0;
            lVar14 = 0;
            do {
              uVar3 = 0;
              if ((long)(int)uVar2 != 0) {
                uVar3 = (undefined1)((lVar14 + ((int)uVar2 >> 1)) / (long)(int)uVar2);
              }
              if (iVar22 < iVar5) {
                lVar13 = lVar15;
                iVar24 = iVar22;
                do {
                  if (0 < iVar25) {
                    lVar10 = lVar13;
                    do {
                      *(undefined1 *)(*(long *)(lVar9 + lVar20 * 8) + lVar10) = uVar3;
                      lVar10 = lVar10 + 1;
                    } while ((ulong)(iVar25 - 1) + 1 + lVar13 != lVar10);
                  }
                  iVar24 = iVar24 + iVar23;
                  lVar13 = lVar13 + iVar23;
                } while (iVar24 < iVar5);
              }
              lVar14 = lVar14 + 0xff;
              iVar22 = iVar22 + iVar25;
              lVar15 = lVar15 + iVar25;
            } while (lVar14 != ((ulong)uVar2 + 1) * 0xff);
            iVar22 = (int)param_1[0x12];
          }
          iVar24 = (int)lVar20;
          piVar19 = (int *)(piVar19 + 1);
          lVar20 = lVar20 + 1;
          iVar23 = iVar25;
        } while (iVar24 + 1 < iVar22);
      }
      *(long *)(lVar18 + 0x20) = lVar9;
      *(int *)(lVar18 + 0x28) = iVar5;
      FUN_0098c934((long)(param_1));
      if ((int)param_1[0xe] == 2) {
        lVar9 = param_1[0x11];
        if (0 < (int)param_1[0x12]) {
          iVar5 = 0;
          puVar6 = (undefined8 *)(param_1[0x52] + 0x70);
          do {
            iVar5 = iVar5 + 1;
            uVar8 = lift_icall((void *)(param_1[1] + 8), param_1,1,(ulong)((long)lVar9 + 2) << 1);
            lVar18 = param_1[0x12];
            *puVar6 = (undefined8)(uVar8);
            puVar6 = (undefined8 *)(puVar6 + 1);
          } while (iVar5 < (int)lVar18);
          return;
        }
      }
      return;
    }
    do {
      do {
        iVar5 = (int)uVar17;
        if ((int)param_1[8] != 2) {
          lVar9 = 0;
          bVar4 = false;
          goto LAB_0098dd0c;
        }
        iVar22 = *(int *)(lVar18 + 0x40);
        iVar23 = 0;
        if (iVar22 != 0) {
          iVar23 = iVar5 / iVar22;
        }
        uVar7 = (long)iVar23 * (long)(iVar22 + 1);
        if (lVar20 < (long)uVar7) goto LAB_0098dd28;
        *(int *)(lVar18 + 0x40) = iVar22 + 1;
        uVar17 = uVar7 & 0xffffffff;
      } while (uVar2 == 1);
      iVar5 = *(int *)(lVar18 + 0x3c);
      iVar22 = 0;
      if (iVar5 != 0) {
        iVar22 = (int)uVar7 / iVar5;
      }
      uVar7 = (long)iVar22 * (long)(iVar5 + 1);
      if (lVar20 < (long)uVar7) goto LAB_0098dcd4;
      *(int *)(lVar18 + 0x3c) = iVar5 + 1;
      uVar17 = uVar7 & 0xffffffff;
    } while (uVar2 == 2);
    iVar5 = *(int *)(lVar18 + 0x44);
    iVar22 = 0;
    if (iVar5 != 0) {
      iVar22 = (int)uVar7 / iVar5;
    }
    uVar7 = (long)iVar22 * (long)(iVar5 + 1);
    if ((long)uVar7 <= lVar20) {
      *(int *)(lVar18 + 0x44) = iVar5 + 1;
      uVar17 = uVar7 & 0xffffffff;
    }
  } while( true );
  while( true ) {
    piVar19[lVar9] = iVar22 + 1;
    lVar9 = lVar9 + 1;
    uVar17 = uVar7 & 0xffffffff;
    bVar4 = true;
    if ((int)uVar2 <= (int)lVar9) break;
LAB_0098dd0c:
    iVar5 = (int)uVar17;
    iVar22 = piVar19[lVar9];
    iVar23 = 0;
    if (iVar22 != 0) {
      iVar23 = iVar5 / iVar22;
    }
    uVar7 = (long)iVar23 * (long)(iVar22 + 1);
    if (lVar20 < (long)uVar7) {
      if (!bVar4) goto LAB_0098dd28;
      break;
    }
  }
  goto LAB_0098dcd4;
}

static lift_fn_register lift_reg_lift_c_jinit_1pass_quantizer_88da3c(0x88da3cUL, (void *)static_cast<void (*)(long *)>(&lift_c_jinit_1pass_quantizer));
