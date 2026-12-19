#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099d2e0 @ 0x99d2e0

void FUN_0099d2e0(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5) LIFT_C_LABEL("FUN_0099d2e0");
void FUN_0099d2e0(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  char *pcVar8;
  undefined8 *puVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  long lVar13;
  uint uVar14;
  ulong uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  char cVar18;
  char cVar20;
  char cVar21;
  char cVar22;
  char cVar23;
  char cVar24;
  char cVar25;
  undefined8 uVar19;
  char cVar26;
  char cVar27;
  char cVar29;
  char cVar30;
  char cVar31;
  char cVar32;
  char cVar33;
  char cVar34;
  undefined8 uVar28;
  char cVar35;
  undefined8 uVar36;
  undefined8 uVar37;
  
  uVar5 = *(uint *)(param_1 + 0x88);
  uVar15 = (ulong)uVar5;
  uVar1 = (uVar5 - 0x10 >> 4) + 1;
  uVar6 = uVar1 * 0x10;
joined_r0x0099d318:
  while( true ) {
    do {
      param_5 = param_5 + -1;
      if (param_5 < 0) {
        return;
      }
      pcVar12 = (char *)(*(char **)(param_2[2] + (ulong)param_3 * 8));
      pcVar10 = (char *)(*(char **)(*param_2 + (ulong)param_3 * 8));
      pcVar11 = (char *)(*(char **)(param_2[1] + (ulong)param_3 * 8));
      param_3 = param_3 + 1;
      puVar9 = (undefined8 *)(param_4 + 1);
      pcVar8 = (char *)*param_4;
      param_4 = puVar9;
    } while (uVar5 == 0);
    pcVar7 = (char *)(pcVar8 + uVar15 * 3);
    if ((0xf < uVar5 &&
         ((pcVar10 + uVar15 <= pcVar8 || pcVar7 <= pcVar10) &&
         (pcVar11 + uVar15 <= pcVar8 || pcVar7 <= pcVar11))) &&
       (pcVar12 + uVar15 <= pcVar8 || pcVar7 <= pcVar12)) break;
    lVar13 = 0;
    do {
      cVar18 = pcVar11[lVar13];
      cVar20 = pcVar12[lVar13];
      cVar21 = pcVar10[lVar13];
      lVar13 = lVar13 + 1;
      pcVar8[1] = cVar18;
      pcVar8[2] = cVar18 + cVar20 + -0x80;
      *pcVar8 = cVar18 + cVar21 + -0x80;
      pcVar8 = (char *)(pcVar8 + 3);
    } while ((uint)lVar13 < uVar5);
  }
  if (0xe < uVar5 - 1) goto code_r0x0099d3ac;
  uVar14 = 0;
  goto LAB_0099d424;
code_r0x0099d3ac:
  lVar13 = 0;
  uVar14 = 0;
  pcVar7 = (char *)(pcVar8);
  do {
    pcVar4 = (char *)(pcVar12 + lVar13);
    uVar14 = uVar14 + 1;
    uVar28 = *(undefined8 *)(pcVar11 + lVar13 + 8);
    uVar19 = *(undefined8 *)(pcVar11 + lVar13);
    uVar37 = *(undefined8 *)(pcVar10 + lVar13 + 8);
    uVar36 = *(undefined8 *)(pcVar10 + lVar13);
    lVar13 = lVar13 + 0x10;
    uVar17 = *(undefined8 *)(pcVar4 + 8);
    uVar16 = *(undefined8 *)pcVar4;
    cVar18 = (char)uVar19;
    cVar20 = (char)((ulong)uVar19 >> 8);
    cVar21 = (char)((ulong)uVar19 >> 0x10);
    cVar22 = (char)((ulong)uVar19 >> 0x18);
    cVar23 = (char)((ulong)uVar19 >> 0x20);
    cVar24 = (char)((ulong)uVar19 >> 0x28);
    cVar25 = (char)((ulong)uVar19 >> 0x30);
    cVar26 = (char)((ulong)uVar19 >> 0x38);
    cVar27 = (char)uVar28;
    cVar29 = (char)((ulong)uVar28 >> 8);
    cVar30 = (char)((ulong)uVar28 >> 0x10);
    cVar31 = (char)((ulong)uVar28 >> 0x18);
    cVar32 = (char)((ulong)uVar28 >> 0x20);
    cVar33 = (char)((ulong)uVar28 >> 0x28);
    cVar34 = (char)((ulong)uVar28 >> 0x30);
    cVar35 = (char)((ulong)uVar28 >> 0x38);
    *pcVar7 = (char)uVar36 + cVar18 + -0x80;
    pcVar7[1] = cVar18;
    pcVar7[2] = cVar18 + (char)uVar16 + -0x80;
    pcVar7[3] = (char)((ulong)uVar36 >> 8) + cVar20 + -0x80;
    pcVar7[4] = cVar20;
    pcVar7[5] = cVar20 + (char)((ulong)uVar16 >> 8) + -0x80;
    pcVar7[6] = (char)((ulong)uVar36 >> 0x10) + cVar21 + -0x80;
    pcVar7[7] = cVar21;
    pcVar7[8] = cVar21 + (char)((ulong)uVar16 >> 0x10) + -0x80;
    pcVar7[9] = (char)((ulong)uVar36 >> 0x18) + cVar22 + -0x80;
    pcVar7[10] = cVar22;
    pcVar7[0xb] = cVar22 + (char)((ulong)uVar16 >> 0x18) + -0x80;
    pcVar7[0xc] = (char)((ulong)uVar36 >> 0x20) + cVar23 + -0x80;
    pcVar7[0xd] = cVar23;
    pcVar7[0xe] = cVar23 + (char)((ulong)uVar16 >> 0x20) + -0x80;
    pcVar7[0xf] = (char)((ulong)uVar36 >> 0x28) + cVar24 + -0x80;
    pcVar7[0x10] = cVar24;
    pcVar7[0x11] = cVar24 + (char)((ulong)uVar16 >> 0x28) + -0x80;
    pcVar7[0x12] = (char)((ulong)uVar36 >> 0x30) + cVar25 + -0x80;
    pcVar7[0x13] = cVar25;
    pcVar7[0x14] = cVar25 + (char)((ulong)uVar16 >> 0x30) + -0x80;
    pcVar7[0x15] = (char)((ulong)uVar36 >> 0x38) + cVar26 + -0x80;
    pcVar7[0x16] = cVar26;
    pcVar7[0x17] = cVar26 + (char)((ulong)uVar16 >> 0x38) + -0x80;
    pcVar7[0x18] = (char)uVar37 + cVar27 + -0x80;
    pcVar7[0x19] = cVar27;
    pcVar7[0x1a] = cVar27 + (char)uVar17 + -0x80;
    pcVar7[0x1b] = (char)((ulong)uVar37 >> 8) + cVar29 + -0x80;
    pcVar7[0x1c] = cVar29;
    pcVar7[0x1d] = cVar29 + (char)((ulong)uVar17 >> 8) + -0x80;
    pcVar7[0x1e] = (char)((ulong)uVar37 >> 0x10) + cVar30 + -0x80;
    pcVar7[0x1f] = cVar30;
    pcVar7[0x20] = cVar30 + (char)((ulong)uVar17 >> 0x10) + -0x80;
    pcVar7[0x21] = (char)((ulong)uVar37 >> 0x18) + cVar31 + -0x80;
    pcVar7[0x22] = cVar31;
    pcVar7[0x23] = cVar31 + (char)((ulong)uVar17 >> 0x18) + -0x80;
    pcVar7[0x24] = (char)((ulong)uVar37 >> 0x20) + cVar32 + -0x80;
    pcVar7[0x25] = cVar32;
    pcVar7[0x26] = cVar32 + (char)((ulong)uVar17 >> 0x20) + -0x80;
    pcVar7[0x27] = (char)((ulong)uVar37 >> 0x28) + cVar33 + -0x80;
    pcVar7[0x28] = cVar33;
    pcVar7[0x29] = cVar33 + (char)((ulong)uVar17 >> 0x28) + -0x80;
    pcVar7[0x2a] = (char)((ulong)uVar37 >> 0x30) + cVar34 + -0x80;
    pcVar7[0x2b] = cVar34;
    pcVar7[0x2c] = cVar34 + (char)((ulong)uVar17 >> 0x30) + -0x80;
    pcVar7[0x2d] = (char)((ulong)uVar37 >> 0x38) + cVar35 + -0x80;
    pcVar7[0x2e] = cVar35;
    pcVar7[0x2f] = cVar35 + (char)((ulong)uVar17 >> 0x38) + -0x80;
    pcVar7 = (char *)(pcVar7 + 0x30);
  } while (uVar14 < uVar1);
  pcVar8 = (char *)(pcVar8 + (ulong)uVar6 * 3);
  if (uVar5 != uVar6) {
    uVar14 = uVar6;
LAB_0099d424:
    uVar2 = uVar14 + 1;
    cVar18 = pcVar11[uVar14];
    cVar20 = pcVar12[uVar14];
    cVar21 = pcVar10[uVar14];
    pcVar8[1] = cVar18;
    pcVar8[2] = cVar18 + cVar20 + -0x80;
    *pcVar8 = cVar18 + cVar21 + -0x80;
    if (uVar2 < uVar5) {
      cVar18 = pcVar11[uVar2];
      uVar3 = uVar14 + 2;
      cVar20 = pcVar12[uVar2];
      cVar21 = pcVar10[uVar2];
      pcVar8[4] = cVar18;
      pcVar8[5] = cVar18 + cVar20 + -0x80;
      pcVar8[3] = cVar18 + cVar21 + -0x80;
      if (uVar3 < uVar5) {
        cVar18 = pcVar11[uVar3];
        uVar2 = uVar14 + 3;
        cVar20 = pcVar12[uVar3];
        cVar21 = pcVar10[uVar3];
        pcVar8[7] = cVar18;
        pcVar8[8] = cVar18 + cVar20 + -0x80;
        pcVar8[6] = cVar18 + cVar21 + -0x80;
        if (uVar2 < uVar5) {
          cVar18 = pcVar11[uVar2];
          uVar3 = uVar14 + 4;
          cVar20 = pcVar12[uVar2];
          cVar21 = pcVar10[uVar2];
          pcVar8[10] = cVar18;
          pcVar8[0xb] = cVar18 + cVar20 + -0x80;
          pcVar8[9] = cVar18 + cVar21 + -0x80;
          if (uVar3 < uVar5) {
            cVar18 = pcVar11[uVar3];
            uVar2 = uVar14 + 5;
            cVar20 = pcVar12[uVar3];
            cVar21 = pcVar10[uVar3];
            pcVar8[0xd] = cVar18;
            pcVar8[0xe] = cVar18 + cVar20 + -0x80;
            pcVar8[0xc] = cVar18 + cVar21 + -0x80;
            if (uVar2 < uVar5) {
              cVar18 = pcVar11[uVar2];
              uVar3 = uVar14 + 6;
              cVar20 = pcVar12[uVar2];
              cVar21 = pcVar10[uVar2];
              pcVar8[0x10] = cVar18;
              pcVar8[0x11] = cVar18 + cVar20 + -0x80;
              pcVar8[0xf] = cVar18 + cVar21 + -0x80;
              if (uVar3 < uVar5) {
                cVar18 = pcVar11[uVar3];
                uVar2 = uVar14 + 7;
                cVar20 = pcVar12[uVar3];
                cVar21 = pcVar10[uVar3];
                pcVar8[0x13] = cVar18;
                pcVar8[0x14] = cVar18 + cVar20 + -0x80;
                pcVar8[0x12] = cVar18 + cVar21 + -0x80;
                if (uVar2 < uVar5) {
                  cVar18 = pcVar11[uVar2];
                  uVar3 = uVar14 + 8;
                  cVar20 = pcVar12[uVar2];
                  cVar21 = pcVar10[uVar2];
                  pcVar8[0x16] = cVar18;
                  pcVar8[0x17] = cVar18 + cVar20 + -0x80;
                  pcVar8[0x15] = cVar18 + cVar21 + -0x80;
                  if (uVar3 < uVar5) {
                    cVar18 = pcVar11[uVar3];
                    uVar2 = uVar14 + 9;
                    cVar20 = pcVar12[uVar3];
                    cVar21 = pcVar10[uVar3];
                    pcVar8[0x19] = cVar18;
                    pcVar8[0x1a] = cVar18 + cVar20 + -0x80;
                    pcVar8[0x18] = cVar18 + cVar21 + -0x80;
                    if (uVar2 < uVar5) {
                      cVar18 = pcVar11[uVar2];
                      uVar3 = uVar14 + 10;
                      cVar20 = pcVar12[uVar2];
                      cVar21 = pcVar10[uVar2];
                      pcVar8[0x1c] = cVar18;
                      pcVar8[0x1d] = cVar18 + cVar20 + -0x80;
                      pcVar8[0x1b] = cVar18 + cVar21 + -0x80;
                      if (uVar3 < uVar5) {
                        cVar18 = pcVar11[uVar3];
                        uVar2 = uVar14 + 0xb;
                        cVar20 = pcVar12[uVar3];
                        cVar21 = pcVar10[uVar3];
                        pcVar8[0x1f] = cVar18;
                        pcVar8[0x20] = cVar18 + cVar20 + -0x80;
                        pcVar8[0x1e] = cVar18 + cVar21 + -0x80;
                        if (uVar2 < uVar5) {
                          cVar18 = pcVar11[uVar2];
                          uVar3 = uVar14 + 0xc;
                          cVar20 = pcVar12[uVar2];
                          cVar21 = pcVar10[uVar2];
                          pcVar8[0x22] = cVar18;
                          pcVar8[0x23] = cVar18 + cVar20 + -0x80;
                          pcVar8[0x21] = cVar18 + cVar21 + -0x80;
                          if (uVar3 < uVar5) {
                            cVar18 = pcVar11[uVar3];
                            uVar2 = uVar14 + 0xd;
                            cVar20 = pcVar12[uVar3];
                            cVar21 = pcVar10[uVar3];
                            pcVar8[0x25] = cVar18;
                            pcVar8[0x26] = cVar18 + cVar20 + -0x80;
                            pcVar8[0x24] = cVar18 + cVar21 + -0x80;
                            if (uVar2 < uVar5) {
                              cVar18 = pcVar11[uVar2];
                              uVar14 = uVar14 + 0xe;
                              cVar20 = pcVar12[uVar2];
                              cVar21 = pcVar10[uVar2];
                              pcVar8[0x28] = cVar18;
                              pcVar8[0x29] = cVar18 + cVar20 + -0x80;
                              pcVar8[0x27] = cVar18 + cVar21 + -0x80;
                              if (uVar14 < uVar5) {
                                cVar18 = pcVar11[uVar14];
                                cVar20 = pcVar12[uVar14];
                                cVar21 = pcVar10[uVar14];
                                pcVar8[0x2b] = cVar18;
                                pcVar8[0x2c] = cVar18 + cVar20 + -0x80;
                                pcVar8[0x2a] = cVar18 + cVar21 + -0x80;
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
  goto joined_r0x0099d318;
}


static lift_fn_register lift_reg_FUN_0099d2e0(0x89d2e0UL, (void *)static_cast<void (*)(long, long *, uint, undefined8 *, int)>(&FUN_0099d2e0));
