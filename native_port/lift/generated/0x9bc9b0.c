#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009bc9b0 @ 0x9bc9b0

undefined8
lift_c_FUN_009bc9b0(int param_1,long param_2,uint param_3,long *param_4,uint *param_5,char *param_6) LIFT_C_LABEL("FUN_009bc9b0");
undefined8
lift_c_FUN_009bc9b0(int param_1,long param_2,uint param_3,long *param_4,uint *param_5,char *param_6)

{
  long lVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  undefined1 *puVar7;
  long lVar8;
  uint uVar9;
  ushort uVar10;
  long lVar11;
  ulong uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  ulong uVar16;
  uint uVar17;
  uint uVar18;
  undefined1 uVar19;
  uint uVar20;
  int iVar21;
  uint uVar22;
  uint uVar23;
  ulong uVar24;
  uint uVar25;
  char *pcVar26;
  char *pcVar27;
  ushort local_40 [17];
  ushort local_1e [4];
  short local_16;
  short local_14;
  short local_12;
  short local_10;
  short local_e;
  short local_c;
  short local_a;
  short local_8;
  short local_6;
  short local_4;
  short local_2;
  
  lVar11 = 0;
  local_40[0] = 0;
  local_40[1] = 0;
  local_40[2] = 0;
  local_40[3] = 0;
  local_40[4] = 0;
  local_40[5] = 0;
  local_40[6] = 0;
  local_40[7] = 0;
  local_40[8] = 0;
  local_40[9] = 0;
  local_40[10] = 0;
  local_40[0xb] = 0;
  local_40[0xc] = 0;
  local_40[0xd] = 0;
  local_40[0xe] = 0;
  local_40[0xf] = 0;
  if (param_3 != 0) {
    do {
      lVar1 = lVar11 * 2;
      lVar11 = lVar11 + 1;
      uVar13 = (uint)*(ushort *)(param_2 + lVar1);
      local_40[(int)uVar13] = local_40[(int)uVar13] + 1;
    } while ((uint)lVar11 < param_3);
  }
  uVar13 = *param_5;
  uVar25 = (uint)local_40[0xf];
  if (uVar25 == 0) {
    if (local_40[0xe] != 0) {
      uVar20 = 0xe;
      goto LAB_009bcae4;
    }
    if (local_40[0xd] != 0) {
      uVar20 = 0xd;
      goto LAB_009bcae4;
    }
    if (local_40[0xc] != 0) {
      uVar20 = 0xc;
      goto LAB_009bcae4;
    }
    if (local_40[0xb] != 0) {
      uVar20 = 0xb;
      goto LAB_009bcae4;
    }
    if (local_40[10] != 0) {
      uVar20 = 10;
      goto LAB_009bcae4;
    }
    if (local_40[9] != 0) {
      uVar20 = 9;
      goto LAB_009bcae4;
    }
    if (local_40[8] != 0) {
      uVar20 = 8;
      goto LAB_009bcae4;
    }
    if (local_40[7] != 0) {
      uVar20 = 7;
      goto LAB_009bcae4;
    }
    if (local_40[6] != 0) {
      uVar20 = 6;
      goto LAB_009bcae4;
    }
    if (local_40[5] != 0) {
      uVar20 = 5;
      goto LAB_009bcae4;
    }
    if (local_40[4] != 0) {
      uVar20 = 4;
      goto LAB_009bcae4;
    }
    if (local_40[3] != 0) {
      uVar20 = 3;
      goto LAB_009bcae4;
    }
    if (local_40[2] != 0) {
      uVar20 = 2;
      goto LAB_009bcae4;
    }
    if (local_40[1] == 0) {
      puVar7 = (undefined1 *)*param_4;
      *param_4 = (long)(puVar7 + 4);
      *puVar7 = 0x40;
      puVar7[1] = 1;
      *(undefined2 *)(puVar7 + 2) = 0;
      puVar7 = (undefined1 *)*param_4;
      *param_4 = (long)(puVar7 + 4);
      *puVar7 = 0x40;
      puVar7[1] = 1;
      *(undefined2 *)(puVar7 + 2) = 0;
      *param_5 = 1;
      return 0;
    }
    uVar20 = 1;
    if (uVar13 < 2) goto LAB_009bd2d4;
LAB_009bd2cc:
    uVar13 = 1;
  }
  else {
    uVar20 = 0xf;
LAB_009bcae4:
    if ((uVar20 < uVar13) && (uVar13 = uVar20, uVar20 == 1)) goto LAB_009bd2cc;
    if (local_40[1] == 0) {
      if (uVar20 == 2) {
LAB_009bd268:
        uVar23 = uVar20;
      }
      else if (local_40[2] == 0) {
        if (uVar20 == 3) goto LAB_009bd268;
        if (local_40[3] == 0) {
          if (uVar20 == 4) goto LAB_009bd268;
          if (local_40[4] == 0) {
            if (uVar20 == 5) goto LAB_009bd268;
            if (local_40[5] == 0) {
              if ((uVar20 == 6) || (local_40[6] != 0)) {
                uVar23 = 6;
              }
              else {
                if (uVar20 == 7) goto LAB_009bd268;
                if (local_40[7] == 0) {
                  if (uVar20 == 8) goto LAB_009bd268;
                  if (local_40[8] == 0) {
                    if (uVar20 == 9) goto LAB_009bd268;
                    if (local_40[9] == 0) {
                      if (uVar20 == 10) goto LAB_009bd268;
                      if (local_40[10] == 0) {
                        if ((uVar20 == 0xb) || (local_40[0xb] != 0)) {
                          uVar23 = 0xb;
                        }
                        else {
                          if (uVar20 == 0xc) goto LAB_009bd268;
                          if (local_40[0xc] == 0) {
                            if (uVar20 == 0xd) goto LAB_009bd268;
                            if (local_40[0xd] == 0) {
                              if (uVar20 == 0xf) {
                                uVar23 = 0xe;
                                if (local_40[0xe] == 0) {
                                  uVar23 = uVar20;
                                }
                              }
                              else {
                                uVar23 = 0xe;
                              }
                            }
                            else {
                              uVar23 = 0xd;
                            }
                          }
                          else {
                            uVar23 = 0xc;
                          }
                        }
                      }
                      else {
                        uVar23 = 10;
                      }
                    }
                    else {
                      uVar23 = 9;
                    }
                  }
                  else {
                    uVar23 = 8;
                  }
                }
                else {
                  uVar23 = 7;
                }
              }
            }
            else {
              uVar23 = 5;
            }
          }
          else {
            uVar23 = 4;
          }
        }
        else {
          uVar23 = 3;
        }
      }
      else {
        uVar23 = 2;
      }
      iVar21 = 2;
      goto LAB_009bcbdc;
    }
  }
LAB_009bd2d4:
  iVar21 = 2 - (uint)local_40[1];
  if (iVar21 < 0) {
    return 0xffffffff;
  }
  uVar23 = 1;
LAB_009bcbdc:
  iVar21 = iVar21 * 2 - (uint)local_40[2];
  if (((((iVar21 < 0) || (iVar21 = iVar21 * 2 - (uint)local_40[3], iVar21 < 0)) ||
       (iVar21 = iVar21 * 2 - (uint)local_40[4], iVar21 < 0)) ||
      ((iVar21 = iVar21 * 2 - (uint)local_40[5], iVar21 < 0 ||
       (iVar21 = iVar21 * 2 - (uint)local_40[6], iVar21 < 0)))) ||
     ((((iVar21 = iVar21 * 2 - (uint)local_40[7], iVar21 < 0 ||
        ((iVar21 = iVar21 * 2 - (uint)local_40[8], iVar21 < 0 ||
         (iVar21 = iVar21 * 2 - (uint)local_40[9], iVar21 < 0)))) ||
       (iVar21 = iVar21 * 2 - (uint)local_40[10], iVar21 < 0)) ||
      ((((iVar21 = iVar21 * 2 - (uint)local_40[0xb], iVar21 < 0 ||
         (iVar21 = iVar21 * 2 - (uint)local_40[0xc], iVar21 < 0)) ||
        (iVar21 = iVar21 * 2 - (uint)local_40[0xd], iVar21 < 0)) ||
       (((iVar21 = iVar21 * 2 - (uint)local_40[0xe], iVar21 < 0 ||
         (uVar17 = iVar21 * 2, (int)(uVar17 - uVar25) < 0)) ||
        ((uVar17 != uVar25 && ((uVar20 != 1 || (param_1 == 0)))))))))))) {
    return 0xffffffff;
  }
  lVar11 = 0;
  local_1e[3] = local_40[1] + local_40[2] + local_40[3];
  local_16 = local_1e[3] + local_40[4];
  local_14 = local_16 + local_40[5];
  local_1e[0] = 0;
  local_12 = local_14 + local_40[6];
  local_1e[1] = local_40[1];
  local_1e[2] = local_40[1] + local_40[2];
  local_10 = local_12 + local_40[7];
  local_e = local_10 + local_40[8];
  local_c = local_e + local_40[9];
  local_a = local_c + local_40[10];
  local_8 = local_a + local_40[0xb];
  local_6 = local_8 + local_40[0xc];
  local_4 = local_6 + local_40[0xd];
  local_2 = local_4 + local_40[0xe];
  if (param_3 != 0) {
    do {
      uVar10 = *(ushort *)(param_2 + lVar11 * 2);
      if (uVar10 != 0) {
        uVar3 = local_40[(long)(int)(uint)(ulong)uVar10 + 0x10];
        local_40[(long)(int)(uint)(ulong)uVar10 + 0x10] = uVar3 + 1;
        *(short *)(param_6 + (ulong)uVar3 * 2) = (short)lVar11;
      }
      lVar11 = lVar11 + 1;
    } while ((uint)lVar11 < param_3);
  }
  uVar25 = uVar23;
  if (param_1 == 0) {
    if (uVar23 < uVar13) {
      uVar25 = uVar13;
    }
    lVar11 = *param_4;
    uVar13 = 1 << (ulong)(uVar25 & 0x1f);
    bVar6 = false;
    iVar21 = 0x13;
    pcVar26 = (char *)(param_6);
    pcVar27 = (char *)(param_6);
  }
  else {
    if (param_1 == 1) {
      iVar21 = 0x100;
      pcVar27 = (char *)("d block type");
      pcVar26 = (char *)("h or distance symbols");
    }
    else {
      iVar21 = -1;
      pcVar27 = (char *)("\x10");
      pcVar26 = (char *)("\x01");
    }
    if (uVar23 < uVar13) {
      uVar25 = uVar13;
    }
    bVar6 = param_1 == 1;
    uVar13 = 1 << (ulong)(uVar25 & 0x1f);
    lVar11 = *param_4;
    if (0x354 < uVar13) {
      if (bVar6) {
        return 1;
      }
    }
  }
  if ((0x250 < uVar13) && (param_1 == 2)) {
    return 1;
  }
  uVar16 = 0;
  uVar22 = 0;
  uVar24 = 0;
  uVar2 = uVar13 - 1;
  uVar17 = uVar25;
  uVar14 = uVar23;
  uVar18 = 0xffffffff;
  do {
    while( true ) {
      uVar10 = *(ushort *)(param_6 + uVar24 * 2);
      uVar12 = (ulong)uVar10;
      uVar19 = 0;
      if (iVar21 <= (int)(uint)(ulong)uVar10) {
        if (iVar21 < (int)(uint)(ulong)uVar10) {
          uVar10 = *(ushort *)(pcVar26 + (ulong)uVar10 * 2);
          uVar19 = (undefined1)*(undefined2 *)(pcVar27 + uVar12 * 2);
        }
        else {
          uVar10 = 0;
          uVar19 = 0x60;
        }
      }
      uVar4 = 1 << (ulong)(uVar17 & 0x1f);
      uVar15 = (uint)uVar16;
      uVar9 = uVar4;
      do {
        uVar9 = uVar9 - (1 << (ulong)(uVar14 & 0x1f));
        lVar8 = (ulong)(uVar9 + (uVar15 >> (ulong)(uVar22 & 0x1f))) * 4;
        lVar1 = lVar11 + lVar8;
        *(undefined1 *)(lVar11 + lVar8) = uVar19;
        *(char *)(lVar1 + 1) = (char)uVar14;
        *(ushort *)(lVar1 + 2) = uVar10;
      } while (uVar9 != 0);
      for (uVar9 = 1 << (ulong)(uVar23 - 1 & 0x1f); (uVar9 & uVar15) != 0; uVar9 = uVar9 >> 1) {
      }
      if (uVar9 == 0) {
        uVar16 = 0;
      }
      else {
        uVar16 = (ulong)((uVar9 - 1 & uVar15) + uVar9);
      }
      uVar10 = local_40[uVar23];
      uVar24 = (ulong)((int)uVar24 + 1);
      local_40[uVar23] = uVar10 - 1;
      if (uVar10 == 1) {
        if (uVar23 == uVar20) {
          if ((uint)uVar16 != 0) {
            lVar1 = lVar11 + uVar16 * 4;
            *(undefined1 *)(lVar11 + uVar16 * 4) = 0x40;
            *(char *)(lVar1 + 1) = (char)uVar14;
            *(undefined2 *)(lVar1 + 2) = 0;
          }
          *param_4 = *param_4 + (ulong)uVar13 * 4;
          *param_5 = uVar25;
          return 0;
        }
        uVar23 = (uint)*(ushort *)(param_2 + (ulong)*(ushort *)(param_6 + uVar24 * 2) * 2);
      }
      if (uVar25 < uVar23) break;
LAB_009bd214:
      uVar14 = uVar23 - uVar22;
    }
    uVar9 = (uint)uVar16 & uVar2;
    if (uVar9 == uVar18) goto LAB_009bd214;
    lVar11 = lVar11 + (ulong)uVar4 * 4;
    if (uVar22 == 0) {
      uVar22 = uVar25;
    }
    uVar14 = uVar23 - uVar22;
    uVar17 = uVar14;
    if ((uVar23 < uVar20) &&
       (iVar5 = (1 << (ulong)(uVar14 & 0x1f)) - (uint)local_40[uVar23], 0 < iVar5)) {
      uVar17 = uVar14 + 1;
      if ((uVar17 + uVar22 < uVar20) &&
         (iVar5 = iVar5 * 2 - (uint)local_40[uVar17 + uVar22], 0 < iVar5)) {
        uVar17 = uVar14 + 2;
        if ((uVar17 + uVar22 < uVar20) &&
           (iVar5 = iVar5 * 2 - (uint)local_40[uVar17 + uVar22], 0 < iVar5)) {
          uVar18 = uVar14 + 3;
          if (uVar20 <= uVar18 + uVar22) goto LAB_009bd228;
          iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22];
          uVar17 = uVar18;
          if (0 < iVar5) {
            uVar17 = uVar14 + 4;
            if ((uVar17 + uVar22 < uVar20) &&
               (iVar5 = iVar5 * 2 - (uint)local_40[uVar17 + uVar22], 0 < iVar5)) {
              uVar18 = uVar14 + 5;
              if ((uVar18 + uVar22 < uVar20) &&
                 (iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22], 0 < iVar5)) {
                uVar18 = uVar14 + 6;
                if ((uVar18 + uVar22 < uVar20) &&
                   (iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22], 0 < iVar5)) {
                  uVar18 = uVar14 + 7;
                  if ((uVar18 + uVar22 < uVar20) &&
                     (iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22], 0 < iVar5)) {
                    uVar18 = uVar14 + 8;
                    if ((uVar18 + uVar22 < uVar20) &&
                       (iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22], 0 < iVar5)) {
                      uVar17 = uVar14 + 9;
                      if ((uVar20 <= uVar17 + uVar22) ||
                         (iVar5 = iVar5 * 2 - (uint)local_40[uVar17 + uVar22], iVar5 < 1))
                      goto LAB_009bd1b8;
                      uVar18 = uVar14 + 10;
                      if ((uVar18 + uVar22 < uVar20) &&
                         (iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22], 0 < iVar5)) {
                        uVar18 = uVar14 + 0xb;
                        if ((uVar18 + uVar22 < uVar20) &&
                           (iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22], 0 < iVar5)) {
                          uVar18 = uVar14 + 0xc;
                          if ((uVar18 + uVar22 < uVar20) &&
                             (iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22], 0 < iVar5)) {
                            uVar18 = uVar14 + 0xd;
                            if ((uVar18 + uVar22 < uVar20) &&
                               (iVar5 = iVar5 * 2 - (uint)local_40[uVar18 + uVar22], 0 < iVar5)) {
                              uVar17 = uVar14 + 0xe;
                              if ((uVar17 + uVar22 < uVar20) &&
                                 (iVar5 = iVar5 * 2 - (uint)local_40[uVar17 + uVar22], 0 < iVar5)) {
                                uVar18 = uVar14 + 0xf;
                                if ((uVar20 <= uVar18 + uVar22) ||
                                   (uVar17 = uVar14 + 0x10,
                                   (int)(iVar5 * 2 - (uint)local_40[uVar18 + uVar22]) < 1))
                                goto LAB_009bd228;
                              }
                              goto LAB_009bd1b8;
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
LAB_009bd228:
              uVar17 = uVar18;
            }
          }
        }
      }
    }
LAB_009bd1b8:
    uVar13 = uVar13 + (1 << (ulong)(uVar17 & 0x1f));
    if ((0x354 < uVar13) && (bVar6)) {
      return 1;
    }
    if ((0x250 < uVar13) && (param_1 == 2)) {
      return 1;
    }
    lVar1 = (ulong)uVar9 * 4;
    *(char *)(*param_4 + lVar1) = (char)uVar17;
    *(char *)(*param_4 + lVar1 + 1) = (char)uVar25;
    *(short *)(*param_4 + lVar1 + 2) = (short)(lVar11 - *param_4 >> 2);
    uVar18 = uVar9;
  } while( true );
}

static lift_fn_register lift_reg_lift_c_FUN_009bc9b0_8bc9b0(0x8bc9b0UL, (void *)static_cast<undefined8 (*)(int, long, uint, long *, uint *, char *)>(&lift_c_FUN_009bc9b0));
