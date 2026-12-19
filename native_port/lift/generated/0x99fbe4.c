#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099fbe4 @ 0x99fbe4

void FUN_0099fbe4(long *param_1,int param_2,uint param_3,long *param_4) LIFT_C_LABEL("FUN_0099fbe4");
void FUN_0099fbe4(long *param_1,int param_2,uint param_3,long *param_4)

{
  long lVar1;
  undefined8 *puVar2;
  ulong uVar3;
  uint uVar4;
  byte bVar5;
  undefined1 uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  ulong uVar14;
  long lVar15;
  undefined8 *puVar16;
  int iVar17;
  undefined1 *puVar18;
  undefined1 *puVar19;
  int iVar20;
  int *piVar21;
  long lVar22;
  undefined1 *puVar23;
  int iVar24;
  uint *puVar25;
  byte *pbVar26;
  int iVar27;
  uint uVar28;
  byte *pbVar29;
  int iVar30;
  uint auStack_51c [259];
  byte local_110 [264];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (3 < param_3) {
    lVar12 = *param_1;
    *(uint *)(lVar12 + 0x2c) = param_3;
    *(undefined4 *)(lVar12 + 0x28) = 0x34;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  if (param_2 == 0) {
    lVar12 = param_1[(long)(int)param_3 + 0x21];
  }
  else {
    lVar12 = param_1[(long)(int)param_3 + 0x1d];
  }
  if (lVar12 == 0) {
    lVar13 = *param_1;
    *(uint *)(lVar13 + 0x2c) = param_3;
    *(undefined4 *)(lVar13 + 0x28) = 0x34;
    lift_icall((void *)(*param_1), param_1);
  }
  lVar13 = *param_4;
  if (lVar13 == 0) {
    lVar13 = lift_icall((void *)(param_1[1]), param_1,1,0x620);
    *param_4 = lVar13;
  }
  pbVar26 = (byte *)(lVar12 + 1);
  *(long *)(lVar13 + 0x118) = lVar12;
  iVar27 = 1;
  iVar30 = 0;
  pbVar29 = (byte *)(pbVar26);
  do {
    bVar5 = *pbVar29;
    if (0x100 < (int)(iVar30 + (uint)bVar5)) {
      puVar16 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar16 + 5) = 9;
      lift_fcall((unsigned long)(*puVar16), param_1);
    }
    if (bVar5 != 0) {
      lVar15 = (long)iVar30;
      iVar30 = (bVar5 - 1) + iVar30 + 1;
      memset(local_110 + lVar15,iVar27,(long)(int)(bVar5 - 1) + 1);
    }
    iVar27 = iVar27 + 1;
    pbVar29 = (byte *)(pbVar29 + 1);
  } while (iVar27 != 0x11);
  local_110[iVar30] = 0;
  uVar9 = 0;
  iVar27 = 0;
  uVar14 = (ulong)local_110[0];
  if (local_110[0] != 0) {
LAB_0099fd38:
    uVar28 = (uint)uVar14;
    lVar10 = 0;
    iVar17 = iVar27 + 1;
    lVar15 = (long)iVar27;
    do {
      auStack_51c[lVar15 + lVar10 + 1] = uVar9;
      iVar27 = iVar27 + 1;
      uVar9 = uVar9 + 1;
      bVar5 = local_110[lVar10 + iVar17];
      lVar10 = lVar10 + 1;
    } while (local_110[0] == bVar5);
    if (1L << (uVar14 & 0x3f) <= (long)(ulong)uVar9) goto LAB_0099fddc;
    uVar9 = uVar9 * 2;
    while (bVar5 != 0) {
      while( true ) {
        uVar28 = uVar28 + 1;
        uVar14 = (ulong)uVar28;
        local_110[0] = bVar5;
        if (bVar5 == uVar28) goto LAB_0099fd38;
        if (1L << (uVar14 & 0x3f) <= (long)(ulong)uVar9) break;
        uVar9 = uVar9 << 1;
      }
LAB_0099fddc:
      puVar16 = (undefined8 *)*param_1;
      uVar9 = uVar9 << 1;
      *(undefined4 *)(puVar16 + 5) = 9;
      lift_fcall((unsigned long)(*puVar16), param_1);
    }
  }
  if (*(char *)(lVar12 + 1) == '\0') {
    *(undefined8 *)(lVar13 + 8) = 0xffffffffffffffff;
    uVar9 = 0;
  }
  else {
    *(ulong *)(lVar13 + 0x98) = -(ulong)auStack_51c[1];
    uVar9 = (uint)*(byte *)(lVar12 + 1);
    *(ulong *)(lVar13 + 8) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 2) == '\0') {
    *(undefined8 *)(lVar13 + 0x10) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xa0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 2);
    *(ulong *)(lVar13 + 0x10) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 3) == '\0') {
    *(undefined8 *)(lVar13 + 0x18) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xa8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 3);
    *(ulong *)(lVar13 + 0x18) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 4) == '\0') {
    *(undefined8 *)(lVar13 + 0x20) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xb0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 4);
    *(ulong *)(lVar13 + 0x20) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 5) == '\0') {
    *(undefined8 *)(lVar13 + 0x28) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xb8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 5);
    *(ulong *)(lVar13 + 0x28) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 6) == '\0') {
    *(undefined8 *)(lVar13 + 0x30) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xc0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 6);
    *(ulong *)(lVar13 + 0x30) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 7) == '\0') {
    *(undefined8 *)(lVar13 + 0x38) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 200) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 7);
    *(ulong *)(lVar13 + 0x38) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 8) == '\0') {
    *(undefined8 *)(lVar13 + 0x40) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xd0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 8);
    *(ulong *)(lVar13 + 0x40) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 9) == '\0') {
    *(undefined8 *)(lVar13 + 0x48) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xd8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 9);
    *(ulong *)(lVar13 + 0x48) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 10) == '\0') {
    *(undefined8 *)(lVar13 + 0x50) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xe0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 10);
    *(ulong *)(lVar13 + 0x50) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 0xb) == '\0') {
    *(undefined8 *)(lVar13 + 0x58) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xe8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 0xb);
    *(ulong *)(lVar13 + 0x58) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 0xc) == '\0') {
    *(undefined8 *)(lVar13 + 0x60) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xf0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 0xc);
    *(ulong *)(lVar13 + 0x60) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 0xd) == '\0') {
    *(undefined8 *)(lVar13 + 0x68) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0xf8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 0xd);
    *(ulong *)(lVar13 + 0x68) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 0xe) == '\0') {
    *(undefined8 *)(lVar13 + 0x70) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0x100) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 0xe);
    *(ulong *)(lVar13 + 0x70) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 0xf) == '\0') {
    *(undefined8 *)(lVar13 + 0x78) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0x108) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar12 + 0xf);
    *(ulong *)(lVar13 + 0x78) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar12 + 0x10) == '\0') {
    *(undefined8 *)(lVar13 + 0x80) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar13 + 0x110) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    *(ulong *)(lVar13 + 0x80) =
         (ulong)auStack_51c[(long)(int)(*(byte *)(lVar12 + 0x10) + uVar9 + -1) + 1];
  }
  *(undefined8 *)(lVar13 + 0x88) = 0xfffff;
  memset((void *)(lVar13 + 0x120),0,0x400);
  iVar17 = 1;
  iVar27 = 0;
  do {
    if (*pbVar26 != 0) {
      lVar15 = (long)iVar27;
      uVar9 = 1 << (ulong)(8U - iVar17 & 0x1f);
      puVar25 = (uint *)(auStack_51c + lVar15 + 1);
      puVar23 = (undefined1 *)(lVar12 + lVar15 + 0x11);
      uVar14 = lVar12 + lVar15 + 0x12;
      iVar24 = 1;
      do {
        while( true ) {
          iVar7 = *puVar25 << (ulong)(8U - iVar17 & 0x1f);
          lVar22 = (long)iVar7;
          lVar10 = lVar22 + 0x520;
          if (0x14 < uVar9 &&
              (uVar14 <= (ulong)(lVar13 + lVar10) ||
              (undefined1 *)(lVar13 + lVar22 + (long)(int)uVar9 + 0x520) <= (void *)puVar23)) break;
LAB_009a0494:
          puVar18 = (undefined1 *)(lVar13 + lVar10);
          piVar21 = (int *)(lVar13 + (lVar22 + 0x48) * 4);
          do {
            *piVar21 = iVar17;
            puVar19 = (undefined1 *)(puVar18 + 1);
            *puVar18 = *puVar23;
            puVar18 = (undefined1 *)(puVar19);
            piVar21 = (int *)(piVar21 + 1);
          } while (puVar19 != (undefined1 *)(lVar13 + lVar22 + (ulong)(uVar9 - 1) + 0x521));
          iVar24 = iVar24 + 1;
          iVar27 = iVar27 + 1;
          puVar25 = (uint *)(puVar25 + 1);
          puVar23 = (undefined1 *)(puVar23 + 1);
          uVar14 = uVar14 + 1;
          if ((int)(uint)*pbVar26 < iVar24) goto LAB_009a04e4;
        }
        lVar1 = lVar22 * 4 + 0x120;
        uVar3 = lVar13 + lVar1;
        if (uVar3 < uVar14 &&
            (void *)puVar23 < (undefined1 *)(lVar13 + ((long)(int)uVar9 + 0x48 + lVar22) * 4))
        goto LAB_009a0494;
        uVar28 = -((uint)(uVar3 >> 2) & 3) & 3;
        uVar4 = uVar9;
        if (uVar28 < uVar9) {
          uVar4 = uVar28;
        }
        if (uVar4 == 0) {
          lVar11 = (long)puVar23 - lVar15;
          uVar28 = uVar9;
          iVar20 = iVar7;
        }
        else {
          lVar11 = (long)puVar23 - lVar15;
          iVar20 = iVar7 + 1;
          *(int *)(lVar13 + (lVar22 + 0x48) * 4) = iVar17;
          *(undefined1 *)(lVar13 + lVar22 + 0x520) = *(undefined1 *)(lVar11 + lVar15);
          if (uVar4 == 1) {
            uVar28 = uVar9 - 1;
          }
          else {
            lVar22 = (long)iVar20;
            iVar20 = iVar7 + 2;
            *(int *)(lVar13 + (lVar22 + 0x48) * 4) = iVar17;
            *(undefined1 *)(lVar13 + lVar22 + 0x520) = *(undefined1 *)(lVar11 + lVar15);
            if (uVar4 == 3) {
              lVar22 = (long)iVar20;
              iVar20 = iVar7 + 3;
              *(int *)(lVar13 + (lVar22 + 0x48) * 4) = iVar17;
              *(undefined1 *)(lVar13 + lVar22 + 0x520) = *(undefined1 *)(lVar11 + lVar15);
              uVar28 = uVar9 - 3;
            }
            else {
              uVar28 = uVar9 - 2;
            }
          }
        }
        puVar16 = (undefined8 *)(lVar13 + lVar1 + (ulong)uVar4 * 4);
        uVar6 = *(undefined1 *)(lVar11 + lVar15);
        puVar16[1] = (undefined8)(CONCAT44(iVar17,iVar17));
        *puVar16 = (undefined8)(CONCAT44(iVar17,iVar17));
        puVar2 = (undefined8 *)(lVar13 + lVar10 + (ulong)uVar4);
        puVar16[3] = (undefined8)(CONCAT44(iVar17,iVar17));
        puVar16[2] = (undefined8)(CONCAT44(iVar17,iVar17));
        iVar7 = ((uVar9 - uVar4) - 0x10 >> 4) + 1;
        puVar16[5] = (undefined8)(CONCAT44(iVar17,iVar17));
        puVar16[4] = (undefined8)(CONCAT44(iVar17,iVar17));
        puVar16[7] = (undefined8)(CONCAT44(iVar17,iVar17));
        puVar16[6] = (undefined8)(CONCAT44(iVar17,iVar17));
        puVar2[1] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        *puVar2 = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        if (iVar7 != 1) {
          puVar16[9] = (undefined8)(CONCAT44(iVar17,iVar17));
          puVar16[8] = (undefined8)(CONCAT44(iVar17,iVar17));
          puVar16[0xb] = (undefined8)(CONCAT44(iVar17,iVar17));
          puVar16[10] = (undefined8)(CONCAT44(iVar17,iVar17));
          puVar16[0xd] = (undefined8)(CONCAT44(iVar17,iVar17));
          puVar16[0xc] = (undefined8)(CONCAT44(iVar17,iVar17));
          puVar16[0xf] = (undefined8)(CONCAT44(iVar17,iVar17));
          puVar16[0xe] = (undefined8)(CONCAT44(iVar17,iVar17));
          puVar2[3] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
          puVar2[2] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
          if (iVar7 != 2) {
            puVar16[0x11] = (undefined8)(CONCAT44(iVar17,iVar17));
            puVar16[0x10] = (undefined8)(CONCAT44(iVar17,iVar17));
            puVar16[0x13] = (undefined8)(CONCAT44(iVar17,iVar17));
            puVar16[0x12] = (undefined8)(CONCAT44(iVar17,iVar17));
            puVar16[0x15] = (undefined8)(CONCAT44(iVar17,iVar17));
            puVar16[0x14] = (undefined8)(CONCAT44(iVar17,iVar17));
            puVar16[0x17] = (undefined8)(CONCAT44(iVar17,iVar17));
            puVar16[0x16] = (undefined8)(CONCAT44(iVar17,iVar17));
            puVar2[5] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
            puVar2[4] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
            if (iVar7 != 3) {
              puVar16[0x19] = (undefined8)(CONCAT44(iVar17,iVar17));
              puVar16[0x18] = (undefined8)(CONCAT44(iVar17,iVar17));
              puVar16[0x1b] = (undefined8)(CONCAT44(iVar17,iVar17));
              puVar16[0x1a] = (undefined8)(CONCAT44(iVar17,iVar17));
              puVar16[0x1d] = (undefined8)(CONCAT44(iVar17,iVar17));
              puVar16[0x1c] = (undefined8)(CONCAT44(iVar17,iVar17));
              puVar16[0x1f] = (undefined8)(CONCAT44(iVar17,iVar17));
              puVar16[0x1e] = (undefined8)(CONCAT44(iVar17,iVar17));
              puVar2[7] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6
                                                  ,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
              puVar2[6] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6
                                                  ,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
              if (iVar7 != 4) {
                puVar16[0x21] = (undefined8)(CONCAT44(iVar17,iVar17));
                puVar16[0x20] = (undefined8)(CONCAT44(iVar17,iVar17));
                puVar16[0x23] = (undefined8)(CONCAT44(iVar17,iVar17));
                puVar16[0x22] = (undefined8)(CONCAT44(iVar17,iVar17));
                puVar16[0x25] = (undefined8)(CONCAT44(iVar17,iVar17));
                puVar16[0x24] = (undefined8)(CONCAT44(iVar17,iVar17));
                puVar16[0x27] = (undefined8)(CONCAT44(iVar17,iVar17));
                puVar16[0x26] = (undefined8)(CONCAT44(iVar17,iVar17));
                puVar2[9] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(
                                                  uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
                puVar2[8] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(
                                                  uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
                if (iVar7 != 5) {
                  puVar16[0x29] = (undefined8)(CONCAT44(iVar17,iVar17));
                  puVar16[0x28] = (undefined8)(CONCAT44(iVar17,iVar17));
                  puVar16[0x2b] = (undefined8)(CONCAT44(iVar17,iVar17));
                  puVar16[0x2a] = (undefined8)(CONCAT44(iVar17,iVar17));
                  puVar16[0x2d] = (undefined8)(CONCAT44(iVar17,iVar17));
                  puVar16[0x2c] = (undefined8)(CONCAT44(iVar17,iVar17));
                  puVar16[0x2f] = (undefined8)(CONCAT44(iVar17,iVar17));
                  puVar16[0x2e] = (undefined8)(CONCAT44(iVar17,iVar17));
                  puVar2[0xb] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13
                                                  (uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
                  puVar2[10] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(
                                                  uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
                  if (iVar7 != 6) {
                    puVar16[0x31] = (undefined8)(CONCAT44(iVar17,iVar17));
                    puVar16[0x30] = (undefined8)(CONCAT44(iVar17,iVar17));
                    puVar16[0x33] = (undefined8)(CONCAT44(iVar17,iVar17));
                    puVar16[0x32] = (undefined8)(CONCAT44(iVar17,iVar17));
                    puVar16[0x35] = (undefined8)(CONCAT44(iVar17,iVar17));
                    puVar16[0x34] = (undefined8)(CONCAT44(iVar17,iVar17));
                    puVar16[0x37] = (undefined8)(CONCAT44(iVar17,iVar17));
                    puVar16[0x36] = (undefined8)(CONCAT44(iVar17,iVar17));
                    puVar2[0xd] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,
                                                  CONCAT13(uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6
                                                                                        )))))));
                    puVar2[0xc] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,
                                                  CONCAT13(uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6
                                                                                        )))))));
                    if (iVar7 == 8) {
                      puVar16[0x39] = (undefined8)(CONCAT44(iVar17,iVar17));
                      puVar16[0x38] = (undefined8)(CONCAT44(iVar17,iVar17));
                      puVar16[0x3b] = (undefined8)(CONCAT44(iVar17,iVar17));
                      puVar16[0x3a] = (undefined8)(CONCAT44(iVar17,iVar17));
                      puVar16[0x3d] = (undefined8)(CONCAT44(iVar17,iVar17));
                      puVar16[0x3c] = (undefined8)(CONCAT44(iVar17,iVar17));
                      puVar16[0x3f] = (undefined8)(CONCAT44(iVar17,iVar17));
                      puVar16[0x3e] = (undefined8)(CONCAT44(iVar17,iVar17));
                      puVar2[0xf] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,
                                                  CONCAT13(uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6
                                                                                        )))))));
                      puVar2[0xe] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,
                                                  CONCAT13(uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6
                                                                                        )))))));
                    }
                  }
                }
              }
            }
          }
        }
        iVar20 = iVar20 + iVar7 * 0x10;
        iVar8 = uVar28 + iVar7 * -0x10;
        if (uVar9 - uVar4 != iVar7 * 0x10) {
          *(int *)(lVar13 + ((long)iVar20 + 0x48) * 4) = iVar17;
          *(undefined1 *)(lVar13 + iVar20 + 0x520) = *(undefined1 *)(lVar11 + lVar15);
          if (iVar8 != 1) {
            *(int *)(lVar13 + ((long)(iVar20 + 1) + 0x48) * 4) = iVar17;
            *(undefined1 *)(lVar13 + (iVar20 + 1) + 0x520) = *(undefined1 *)(lVar11 + lVar15);
            if (iVar8 != 2) {
              *(int *)(lVar13 + ((long)(iVar20 + 2) + 0x48) * 4) = iVar17;
              *(undefined1 *)(lVar13 + (iVar20 + 2) + 0x520) = *(undefined1 *)(lVar11 + lVar15);
              if (iVar8 != 3) {
                *(int *)(lVar13 + ((long)(iVar20 + 3) + 0x48) * 4) = iVar17;
                *(undefined1 *)(lVar13 + (iVar20 + 3) + 0x520) = *(undefined1 *)(lVar11 + lVar15);
                if (iVar8 != 4) {
                  *(int *)(lVar13 + ((long)(iVar20 + 4) + 0x48) * 4) = iVar17;
                  *(undefined1 *)(lVar13 + (iVar20 + 4) + 0x520) = *(undefined1 *)(lVar11 + lVar15);
                  if (iVar8 != 5) {
                    *(int *)(lVar13 + ((long)(iVar20 + 5) + 0x48) * 4) = iVar17;
                    *(undefined1 *)(lVar13 + (iVar20 + 5) + 0x520) =
                         *(undefined1 *)(lVar11 + lVar15);
                    if (iVar8 != 6) {
                      *(int *)(lVar13 + ((long)(iVar20 + 6) + 0x48) * 4) = iVar17;
                      *(undefined1 *)(lVar13 + (iVar20 + 6) + 0x520) =
                           *(undefined1 *)(lVar11 + lVar15);
                      if (iVar8 != 7) {
                        *(int *)(lVar13 + ((long)(iVar20 + 7) + 0x48) * 4) = iVar17;
                        *(undefined1 *)(lVar13 + (iVar20 + 7) + 0x520) =
                             *(undefined1 *)(lVar11 + lVar15);
                        if (iVar8 != 8) {
                          *(int *)(lVar13 + ((long)(iVar20 + 8) + 0x48) * 4) = iVar17;
                          *(undefined1 *)(lVar13 + (iVar20 + 8) + 0x520) =
                               *(undefined1 *)(lVar11 + lVar15);
                          if (iVar8 != 9) {
                            *(int *)(lVar13 + ((long)(iVar20 + 9) + 0x48) * 4) = iVar17;
                            *(undefined1 *)(lVar13 + (iVar20 + 9) + 0x520) =
                                 *(undefined1 *)(lVar11 + lVar15);
                            if (iVar8 != 10) {
                              *(int *)(lVar13 + ((long)(iVar20 + 10) + 0x48) * 4) = iVar17;
                              *(undefined1 *)(lVar13 + (iVar20 + 10) + 0x520) =
                                   *(undefined1 *)(lVar11 + lVar15);
                              if (iVar8 != 0xb) {
                                *(int *)(lVar13 + ((long)(iVar20 + 0xb) + 0x48) * 4) = iVar17;
                                *(undefined1 *)(lVar13 + (iVar20 + 0xb) + 0x520) =
                                     *(undefined1 *)(lVar11 + lVar15);
                                if (iVar8 != 0xc) {
                                  *(int *)(lVar13 + ((long)(iVar20 + 0xc) + 0x48) * 4) = iVar17;
                                  *(undefined1 *)(lVar13 + (iVar20 + 0xc) + 0x520) =
                                       *(undefined1 *)(lVar11 + lVar15);
                                  if (iVar8 != 0xd) {
                                    *(int *)(lVar13 + ((long)(iVar20 + 0xd) + 0x48) * 4) = iVar17;
                                    *(undefined1 *)(lVar13 + (iVar20 + 0xd) + 0x520) =
                                         *(undefined1 *)(lVar11 + lVar15);
                                    if (iVar8 != 0xe) {
                                      *(int *)(lVar13 + ((long)(iVar20 + 0xe) + 0x48) * 4) = iVar17;
                                      *(undefined1 *)(lVar13 + (iVar20 + 0xe) + 0x520) =
                                           *(undefined1 *)(lVar11 + lVar15);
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
        iVar24 = iVar24 + 1;
        iVar27 = iVar27 + 1;
        puVar25 = (uint *)(puVar25 + 1);
        puVar23 = (undefined1 *)(puVar23 + 1);
        uVar14 = uVar14 + 1;
      } while (iVar24 <= (int)(uint)*pbVar26);
    }
LAB_009a04e4:
    iVar17 = iVar17 + 1;
    pbVar26 = (byte *)(pbVar26 + 1);
  } while (iVar17 != 9);
  if ((param_2 != 0) && (iVar30 != 0)) {
    pbVar26 = (byte *)(lVar12 + 0x11);
    pbVar29 = (byte *)(lVar12 + (ulong)(iVar30 - 1) + 0x12);
    do {
      while (0xf < *pbVar26) {
        puVar16 = (undefined8 *)*param_1;
        pbVar26 = (byte *)(pbVar26 + 1);
        *(undefined4 *)(puVar16 + 5) = 9;
        lift_fcall((unsigned long)(*puVar16), param_1);
        if (pbVar26 == pbVar29) goto LAB_009a0550;
      }
      pbVar26 = (byte *)(pbVar26 + 1);
    } while (pbVar26 != pbVar29);
  }
LAB_009a0550:
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FUN_0099fbe4(0x89fbe4UL, (void *)static_cast<void (*)(long *, int, uint, long *)>(&FUN_0099fbe4));
