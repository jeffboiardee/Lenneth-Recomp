#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009a0834 @ 0x9a0834

void FUN_009a0834(long *param_1,uint param_2,long *param_3) LIFT_C_LABEL("FUN_009a0834");
void FUN_009a0834(long *param_1,uint param_2,long *param_3)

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
  undefined1 *puVar11;
  undefined1 *puVar12;
  ulong uVar13;
  int *piVar14;
  long lVar15;
  long lVar16;
  undefined8 *puVar17;
  long lVar18;
  long lVar19;
  long lVar20;
  undefined1 *puVar21;
  int iVar22;
  uint *puVar23;
  int iVar24;
  int iVar25;
  byte *pbVar26;
  uint uVar27;
  byte *pbVar28;
  int iVar29;
  uint auStack_51c [259];
  byte local_110 [264];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if (3 < param_2) {
    lVar15 = *param_1;
    *(uint *)(lVar15 + 0x2c) = param_2;
    *(undefined4 *)(lVar15 + 0x28) = 0x34;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  lVar15 = param_1[(long)(int)param_2 + 0x21];
  if (lVar15 == 0) {
    lVar16 = *param_1;
    *(uint *)(lVar16 + 0x2c) = param_2;
    *(undefined4 *)(lVar16 + 0x28) = 0x34;
    lift_icall((void *)(*param_1), param_1);
  }
  lVar16 = *param_3;
  if (lVar16 == 0) {
    lVar16 = lift_icall((void *)(param_1[1]), param_1,1,0x620);
    *param_3 = lVar16;
  }
  pbVar26 = (byte *)(lVar15 + 1);
  *(long *)(lVar16 + 0x118) = lVar15;
  iVar25 = 0;
  iVar29 = 1;
  pbVar28 = (byte *)(pbVar26);
  do {
    bVar5 = *pbVar28;
    if (0x100 < (int)((uint)bVar5 + iVar25)) {
      puVar17 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar17 + 5) = 9;
      lift_fcall((unsigned long)(*puVar17), param_1);
    }
    if (bVar5 != 0) {
      lVar19 = (long)iVar25;
      iVar25 = iVar25 + 1 + (bVar5 - 1);
      memset(local_110 + lVar19,iVar29,(long)(int)(bVar5 - 1) + 1);
    }
    iVar29 = iVar29 + 1;
    pbVar28 = (byte *)(pbVar28 + 1);
  } while (iVar29 != 0x11);
  local_110[iVar25] = 0;
  iVar29 = 0;
  uVar9 = 0;
  uVar13 = (ulong)local_110[0];
  if (local_110[0] != 0) {
LAB_009a0978:
    uVar27 = (uint)uVar13;
    lVar10 = 0;
    iVar25 = iVar29 + 1;
    lVar19 = (long)iVar29;
    do {
      auStack_51c[lVar19 + lVar10 + 1] = uVar9;
      iVar29 = iVar29 + 1;
      uVar9 = uVar9 + 1;
      bVar5 = local_110[lVar10 + iVar25];
      lVar10 = lVar10 + 1;
    } while (local_110[0] == bVar5);
    if (1L << (uVar13 & 0x3f) <= (long)(ulong)uVar9) goto LAB_009a0a14;
    uVar9 = uVar9 * 2;
    while (bVar5 != 0) {
      while( true ) {
        uVar27 = uVar27 + 1;
        uVar13 = (ulong)uVar27;
        local_110[0] = bVar5;
        if (bVar5 == uVar27) goto LAB_009a0978;
        if (1L << (uVar13 & 0x3f) <= (long)(ulong)uVar9) break;
        uVar9 = uVar9 << 1;
      }
LAB_009a0a14:
      puVar17 = (undefined8 *)*param_1;
      uVar9 = uVar9 << 1;
      *(undefined4 *)(puVar17 + 5) = 9;
      lift_fcall((unsigned long)(*puVar17), param_1);
    }
  }
  if (*(char *)(lVar15 + 1) == '\0') {
    *(undefined8 *)(lVar16 + 8) = 0xffffffffffffffff;
    uVar9 = 0;
  }
  else {
    *(ulong *)(lVar16 + 0x98) = -(ulong)auStack_51c[1];
    uVar9 = (uint)*(byte *)(lVar15 + 1);
    *(ulong *)(lVar16 + 8) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 2) == '\0') {
    *(undefined8 *)(lVar16 + 0x10) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xa0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 2);
    *(ulong *)(lVar16 + 0x10) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 3) == '\0') {
    *(undefined8 *)(lVar16 + 0x18) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xa8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 3);
    *(ulong *)(lVar16 + 0x18) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 4) == '\0') {
    *(undefined8 *)(lVar16 + 0x20) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xb0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 4);
    *(ulong *)(lVar16 + 0x20) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 5) == '\0') {
    *(undefined8 *)(lVar16 + 0x28) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xb8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 5);
    *(ulong *)(lVar16 + 0x28) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 6) == '\0') {
    *(undefined8 *)(lVar16 + 0x30) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xc0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 6);
    *(ulong *)(lVar16 + 0x30) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 7) == '\0') {
    *(undefined8 *)(lVar16 + 0x38) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 200) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 7);
    *(ulong *)(lVar16 + 0x38) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 8) == '\0') {
    *(undefined8 *)(lVar16 + 0x40) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xd0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 8);
    *(ulong *)(lVar16 + 0x40) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 9) == '\0') {
    *(undefined8 *)(lVar16 + 0x48) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xd8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 9);
    *(ulong *)(lVar16 + 0x48) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 10) == '\0') {
    *(undefined8 *)(lVar16 + 0x50) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xe0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 10);
    *(ulong *)(lVar16 + 0x50) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 0xb) == '\0') {
    *(undefined8 *)(lVar16 + 0x58) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xe8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 0xb);
    *(ulong *)(lVar16 + 0x58) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 0xc) == '\0') {
    *(undefined8 *)(lVar16 + 0x60) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xf0) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 0xc);
    *(ulong *)(lVar16 + 0x60) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 0xd) == '\0') {
    *(undefined8 *)(lVar16 + 0x68) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0xf8) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 0xd);
    *(ulong *)(lVar16 + 0x68) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 0xe) == '\0') {
    *(undefined8 *)(lVar16 + 0x70) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0x100) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 0xe);
    *(ulong *)(lVar16 + 0x70) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 0xf) == '\0') {
    *(undefined8 *)(lVar16 + 0x78) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0x108) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    uVar9 = uVar9 + *(byte *)(lVar15 + 0xf);
    *(ulong *)(lVar16 + 0x78) = (ulong)auStack_51c[(long)(int)(uVar9 - 1) + 1];
  }
  if (*(char *)(lVar15 + 0x10) == '\0') {
    *(undefined8 *)(lVar16 + 0x80) = 0xffffffffffffffff;
  }
  else {
    *(ulong *)(lVar16 + 0x110) = (long)(int)uVar9 - (ulong)auStack_51c[(long)(int)uVar9 + 1];
    *(ulong *)(lVar16 + 0x80) =
         (ulong)auStack_51c[(long)(int)(*(byte *)(lVar15 + 0x10) + uVar9 + -1) + 1];
  }
  *(undefined8 *)(lVar16 + 0x88) = 0xfffff;
  memset((void *)(lVar16 + 0x120),0,0x400);
  iVar25 = 1;
  iVar29 = 0;
  do {
    if (*pbVar26 != 0) {
      lVar19 = (long)iVar29;
      uVar9 = 1 << (ulong)(8U - iVar25 & 0x1f);
      puVar23 = (uint *)(auStack_51c + lVar19 + 1);
      puVar21 = (undefined1 *)(lVar15 + lVar19 + 0x11);
      uVar13 = lVar15 + lVar19 + 0x12;
      iVar22 = 1;
      do {
        while( true ) {
          iVar7 = *puVar23 << (ulong)(8U - iVar25 & 0x1f);
          lVar20 = (long)iVar7;
          lVar10 = lVar20 + 0x520;
          if (0x14 < uVar9 &&
              (uVar13 <= (ulong)(lVar16 + lVar10) ||
              (undefined1 *)(lVar16 + lVar20 + (long)(int)uVar9 + 0x520) <= (void *)puVar21)) break;
LAB_009a10c8:
          puVar11 = (undefined1 *)(lVar16 + lVar10);
          piVar14 = (int *)(lVar16 + (lVar20 + 0x48) * 4);
          do {
            *piVar14 = iVar25;
            puVar12 = (undefined1 *)(puVar11 + 1);
            *puVar11 = *puVar21;
            puVar11 = (undefined1 *)(puVar12);
            piVar14 = (int *)(piVar14 + 1);
          } while (puVar12 != (undefined1 *)(lVar16 + lVar20 + (ulong)(uVar9 - 1) + 0x521));
          iVar22 = iVar22 + 1;
          iVar29 = iVar29 + 1;
          puVar23 = (uint *)(puVar23 + 1);
          puVar21 = (undefined1 *)(puVar21 + 1);
          uVar13 = uVar13 + 1;
          if ((int)(uint)*pbVar26 < iVar22) goto LAB_009a1114;
        }
        lVar1 = lVar20 * 4 + 0x120;
        uVar3 = lVar16 + lVar1;
        if (uVar3 < uVar13 &&
            (void *)puVar21 < (undefined1 *)(lVar16 + ((long)(int)uVar9 + 0x48 + lVar20) * 4))
        goto LAB_009a10c8;
        uVar27 = -((uint)(uVar3 >> 2) & 3) & 3;
        uVar4 = uVar9;
        if (uVar27 < uVar9) {
          uVar4 = uVar27;
        }
        if (uVar4 == 0) {
          lVar18 = (long)puVar21 - lVar19;
          iVar24 = iVar7;
          uVar27 = uVar9;
        }
        else {
          lVar18 = (long)puVar21 - lVar19;
          iVar24 = iVar7 + 1;
          *(int *)(lVar16 + (lVar20 + 0x48) * 4) = iVar25;
          *(undefined1 *)(lVar16 + lVar20 + 0x520) = *(undefined1 *)(lVar18 + lVar19);
          if (uVar4 == 1) {
            uVar27 = uVar9 - 1;
          }
          else {
            lVar20 = (long)iVar24;
            iVar24 = iVar7 + 2;
            *(int *)(lVar16 + (lVar20 + 0x48) * 4) = iVar25;
            *(undefined1 *)(lVar16 + lVar20 + 0x520) = *(undefined1 *)(lVar18 + lVar19);
            if (uVar4 == 3) {
              lVar20 = (long)iVar24;
              iVar24 = iVar7 + 3;
              *(int *)(lVar16 + (lVar20 + 0x48) * 4) = iVar25;
              *(undefined1 *)(lVar16 + lVar20 + 0x520) = *(undefined1 *)(lVar18 + lVar19);
              uVar27 = uVar9 - 3;
            }
            else {
              uVar27 = uVar9 - 2;
            }
          }
        }
        puVar17 = (undefined8 *)(lVar16 + lVar1 + (ulong)uVar4 * 4);
        uVar6 = *(undefined1 *)(lVar18 + lVar19);
        puVar17[1] = (undefined8)(CONCAT44(iVar25,iVar25));
        *puVar17 = (undefined8)(CONCAT44(iVar25,iVar25));
        puVar2 = (undefined8 *)(lVar16 + lVar10 + (ulong)uVar4);
        puVar17[3] = (undefined8)(CONCAT44(iVar25,iVar25));
        puVar17[2] = (undefined8)(CONCAT44(iVar25,iVar25));
        iVar7 = ((uVar9 - uVar4) - 0x10 >> 4) + 1;
        puVar17[5] = (undefined8)(CONCAT44(iVar25,iVar25));
        puVar17[4] = (undefined8)(CONCAT44(iVar25,iVar25));
        puVar17[7] = (undefined8)(CONCAT44(iVar25,iVar25));
        puVar17[6] = (undefined8)(CONCAT44(iVar25,iVar25));
        puVar2[1] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        *puVar2 = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
        if (iVar7 != 1) {
          puVar17[9] = (undefined8)(CONCAT44(iVar25,iVar25));
          puVar17[8] = (undefined8)(CONCAT44(iVar25,iVar25));
          puVar17[0xb] = (undefined8)(CONCAT44(iVar25,iVar25));
          puVar17[10] = (undefined8)(CONCAT44(iVar25,iVar25));
          puVar17[0xd] = (undefined8)(CONCAT44(iVar25,iVar25));
          puVar17[0xc] = (undefined8)(CONCAT44(iVar25,iVar25));
          puVar17[0xf] = (undefined8)(CONCAT44(iVar25,iVar25));
          puVar17[0xe] = (undefined8)(CONCAT44(iVar25,iVar25));
          puVar2[3] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
          puVar2[2] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
          if (iVar7 != 2) {
            puVar17[0x11] = (undefined8)(CONCAT44(iVar25,iVar25));
            puVar17[0x10] = (undefined8)(CONCAT44(iVar25,iVar25));
            puVar17[0x13] = (undefined8)(CONCAT44(iVar25,iVar25));
            puVar17[0x12] = (undefined8)(CONCAT44(iVar25,iVar25));
            puVar17[0x15] = (undefined8)(CONCAT44(iVar25,iVar25));
            puVar17[0x14] = (undefined8)(CONCAT44(iVar25,iVar25));
            puVar17[0x17] = (undefined8)(CONCAT44(iVar25,iVar25));
            puVar17[0x16] = (undefined8)(CONCAT44(iVar25,iVar25));
            puVar2[5] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
            puVar2[4] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6,
                                                  CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
            if (iVar7 != 3) {
              puVar17[0x19] = (undefined8)(CONCAT44(iVar25,iVar25));
              puVar17[0x18] = (undefined8)(CONCAT44(iVar25,iVar25));
              puVar17[0x1b] = (undefined8)(CONCAT44(iVar25,iVar25));
              puVar17[0x1a] = (undefined8)(CONCAT44(iVar25,iVar25));
              puVar17[0x1d] = (undefined8)(CONCAT44(iVar25,iVar25));
              puVar17[0x1c] = (undefined8)(CONCAT44(iVar25,iVar25));
              puVar17[0x1f] = (undefined8)(CONCAT44(iVar25,iVar25));
              puVar17[0x1e] = (undefined8)(CONCAT44(iVar25,iVar25));
              puVar2[7] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6
                                                  ,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
              puVar2[6] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(uVar6
                                                  ,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
              if (iVar7 != 4) {
                puVar17[0x21] = (undefined8)(CONCAT44(iVar25,iVar25));
                puVar17[0x20] = (undefined8)(CONCAT44(iVar25,iVar25));
                puVar17[0x23] = (undefined8)(CONCAT44(iVar25,iVar25));
                puVar17[0x22] = (undefined8)(CONCAT44(iVar25,iVar25));
                puVar17[0x25] = (undefined8)(CONCAT44(iVar25,iVar25));
                puVar17[0x24] = (undefined8)(CONCAT44(iVar25,iVar25));
                puVar17[0x27] = (undefined8)(CONCAT44(iVar25,iVar25));
                puVar17[0x26] = (undefined8)(CONCAT44(iVar25,iVar25));
                puVar2[9] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(
                                                  uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
                puVar2[8] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(
                                                  uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
                if (iVar7 != 5) {
                  puVar17[0x29] = (undefined8)(CONCAT44(iVar25,iVar25));
                  puVar17[0x28] = (undefined8)(CONCAT44(iVar25,iVar25));
                  puVar17[0x2b] = (undefined8)(CONCAT44(iVar25,iVar25));
                  puVar17[0x2a] = (undefined8)(CONCAT44(iVar25,iVar25));
                  puVar17[0x2d] = (undefined8)(CONCAT44(iVar25,iVar25));
                  puVar17[0x2c] = (undefined8)(CONCAT44(iVar25,iVar25));
                  puVar17[0x2f] = (undefined8)(CONCAT44(iVar25,iVar25));
                  puVar17[0x2e] = (undefined8)(CONCAT44(iVar25,iVar25));
                  puVar2[0xb] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13
                                                  (uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
                  puVar2[10] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,CONCAT13(
                                                  uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6)))))));
                  if (iVar7 != 6) {
                    puVar17[0x31] = (undefined8)(CONCAT44(iVar25,iVar25));
                    puVar17[0x30] = (undefined8)(CONCAT44(iVar25,iVar25));
                    puVar17[0x33] = (undefined8)(CONCAT44(iVar25,iVar25));
                    puVar17[0x32] = (undefined8)(CONCAT44(iVar25,iVar25));
                    puVar17[0x35] = (undefined8)(CONCAT44(iVar25,iVar25));
                    puVar17[0x34] = (undefined8)(CONCAT44(iVar25,iVar25));
                    puVar17[0x37] = (undefined8)(CONCAT44(iVar25,iVar25));
                    puVar17[0x36] = (undefined8)(CONCAT44(iVar25,iVar25));
                    puVar2[0xd] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,
                                                  CONCAT13(uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6
                                                                                        )))))));
                    puVar2[0xc] = CONCAT17(uVar6,CONCAT16(uVar6,CONCAT15(uVar6,CONCAT14(uVar6,
                                                  CONCAT13(uVar6,CONCAT12(uVar6,CONCAT11(uVar6,uVar6
                                                                                        )))))));
                    if (iVar7 == 8) {
                      puVar17[0x39] = (undefined8)(CONCAT44(iVar25,iVar25));
                      puVar17[0x38] = (undefined8)(CONCAT44(iVar25,iVar25));
                      puVar17[0x3b] = (undefined8)(CONCAT44(iVar25,iVar25));
                      puVar17[0x3a] = (undefined8)(CONCAT44(iVar25,iVar25));
                      puVar17[0x3d] = (undefined8)(CONCAT44(iVar25,iVar25));
                      puVar17[0x3c] = (undefined8)(CONCAT44(iVar25,iVar25));
                      puVar17[0x3f] = (undefined8)(CONCAT44(iVar25,iVar25));
                      puVar17[0x3e] = (undefined8)(CONCAT44(iVar25,iVar25));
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
        iVar24 = iVar24 + iVar7 * 0x10;
        iVar8 = uVar27 + iVar7 * -0x10;
        if (uVar9 - uVar4 != iVar7 * 0x10) {
          *(int *)(lVar16 + ((long)iVar24 + 0x48) * 4) = iVar25;
          *(undefined1 *)(lVar16 + iVar24 + 0x520) = *(undefined1 *)(lVar18 + lVar19);
          if (iVar8 != 1) {
            *(int *)(lVar16 + ((long)(iVar24 + 1) + 0x48) * 4) = iVar25;
            *(undefined1 *)(lVar16 + (iVar24 + 1) + 0x520) = *(undefined1 *)(lVar18 + lVar19);
            if (iVar8 != 2) {
              *(int *)(lVar16 + ((long)(iVar24 + 2) + 0x48) * 4) = iVar25;
              *(undefined1 *)(lVar16 + (iVar24 + 2) + 0x520) = *(undefined1 *)(lVar18 + lVar19);
              if (iVar8 != 3) {
                *(int *)(lVar16 + ((long)(iVar24 + 3) + 0x48) * 4) = iVar25;
                *(undefined1 *)(lVar16 + (iVar24 + 3) + 0x520) = *(undefined1 *)(lVar18 + lVar19);
                if (iVar8 != 4) {
                  *(int *)(lVar16 + ((long)(iVar24 + 4) + 0x48) * 4) = iVar25;
                  *(undefined1 *)(lVar16 + (iVar24 + 4) + 0x520) = *(undefined1 *)(lVar18 + lVar19);
                  if (iVar8 != 5) {
                    *(int *)(lVar16 + ((long)(iVar24 + 5) + 0x48) * 4) = iVar25;
                    *(undefined1 *)(lVar16 + (iVar24 + 5) + 0x520) =
                         *(undefined1 *)(lVar18 + lVar19);
                    if (iVar8 != 6) {
                      *(int *)(lVar16 + ((long)(iVar24 + 6) + 0x48) * 4) = iVar25;
                      *(undefined1 *)(lVar16 + (iVar24 + 6) + 0x520) =
                           *(undefined1 *)(lVar18 + lVar19);
                      if (iVar8 != 7) {
                        *(int *)(lVar16 + ((long)(iVar24 + 7) + 0x48) * 4) = iVar25;
                        *(undefined1 *)(lVar16 + (iVar24 + 7) + 0x520) =
                             *(undefined1 *)(lVar18 + lVar19);
                        if (iVar8 != 8) {
                          *(int *)(lVar16 + ((long)(iVar24 + 8) + 0x48) * 4) = iVar25;
                          *(undefined1 *)(lVar16 + (iVar24 + 8) + 0x520) =
                               *(undefined1 *)(lVar18 + lVar19);
                          if (iVar8 != 9) {
                            *(int *)(lVar16 + ((long)(iVar24 + 9) + 0x48) * 4) = iVar25;
                            *(undefined1 *)(lVar16 + (iVar24 + 9) + 0x520) =
                                 *(undefined1 *)(lVar18 + lVar19);
                            if (iVar8 != 10) {
                              *(int *)(lVar16 + ((long)(iVar24 + 10) + 0x48) * 4) = iVar25;
                              *(undefined1 *)(lVar16 + (iVar24 + 10) + 0x520) =
                                   *(undefined1 *)(lVar18 + lVar19);
                              if (iVar8 != 0xb) {
                                *(int *)(lVar16 + ((long)(iVar24 + 0xb) + 0x48) * 4) = iVar25;
                                *(undefined1 *)(lVar16 + (iVar24 + 0xb) + 0x520) =
                                     *(undefined1 *)(lVar18 + lVar19);
                                if (iVar8 != 0xc) {
                                  *(int *)(lVar16 + ((long)(iVar24 + 0xc) + 0x48) * 4) = iVar25;
                                  *(undefined1 *)(lVar16 + (iVar24 + 0xc) + 0x520) =
                                       *(undefined1 *)(lVar18 + lVar19);
                                  if (iVar8 != 0xd) {
                                    *(int *)(lVar16 + ((long)(iVar24 + 0xd) + 0x48) * 4) = iVar25;
                                    *(undefined1 *)(lVar16 + (iVar24 + 0xd) + 0x520) =
                                         *(undefined1 *)(lVar18 + lVar19);
                                    if (iVar8 != 0xe) {
                                      *(int *)(lVar16 + ((long)(iVar24 + 0xe) + 0x48) * 4) = iVar25;
                                      *(undefined1 *)(lVar16 + (iVar24 + 0xe) + 0x520) =
                                           *(undefined1 *)(lVar18 + lVar19);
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
        iVar22 = iVar22 + 1;
        iVar29 = iVar29 + 1;
        puVar23 = (uint *)(puVar23 + 1);
        puVar21 = (undefined1 *)(puVar21 + 1);
        uVar13 = uVar13 + 1;
      } while (iVar22 <= (int)(uint)*pbVar26);
    }
LAB_009a1114:
    iVar25 = iVar25 + 1;
    pbVar26 = (byte *)(pbVar26 + 1);
    if (iVar25 == 9) {
      if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_FUN_009a0834(0x8a0834UL, (void *)static_cast<void (*)(long *, uint, long *)>(&FUN_009a0834));
