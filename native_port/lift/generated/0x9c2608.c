#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009c2608 @ 0x9c2608

void lift_c_FUN_009c2608(long *param_1,int param_2) LIFT_C_LABEL("FUN_009c2608");
void lift_c_FUN_009c2608(long *param_1,int param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  uint uVar3;
  undefined1 *puVar4;
  ulong uVar5;
  uint uVar6;
  ulong uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  byte bVar14;
  ushort uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  int iVar19;
  long lVar20;
  undefined1 *puVar21;
  ulong uVar22;
  long lVar23;
  long lVar24;
  uint uVar25;
  ulong uVar26;
  ulong uVar27;
  long lVar28;
  undefined1 *puVar29;
  undefined8 *puVar30;
  ulong uVar31;
  long lVar32;
  uint uVar33;
  uint uVar34;
  undefined1 *puVar35;
  undefined4 *puVar36;
  undefined1 *puVar37;
  uint uVar38;
  uint uVar39;
  undefined1 *puVar40;
  undefined1 *puVar41;
  uint uVar42;
  undefined8 *puVar43;
  int iVar44;
  uint uVar45;
  ulong uVar46;
  undefined8 uVar47;
  undefined8 *local_28;
  undefined8 *local_20;
  
  puVar36 = (undefined4 *)param_1[7];
  lVar20 = param_1[4];
  puVar37 = (undefined1 *)(*(undefined1 **)(puVar36 + 0x10));
  uVar8 = puVar36[0xf];
  puVar29 = (undefined1 *)(param_1[3] - 1);
  uVar9 = puVar36[0x1d];
  uVar6 = -(int)(intptr_t)puVar37 & 0xf;
  uVar18 = uVar8 - 1;
  iVar19 = (int)(intptr_t)puVar29;
  if (uVar8 < uVar6) {
    uVar6 = uVar8;
  }
  uVar10 = puVar36[0x1c];
  uVar3 = ((uVar8 - uVar6) - 0x10 >> 4) + 1;
  uVar16 = uVar3 * 0x10;
  iVar11 = puVar36[0xd];
  puVar21 = (undefined1 *)(puVar37 + -1);
  uVar12 = puVar36[0xe];
  puVar4 = (undefined1 *)(puVar29 + ((int)lVar20 - 0x101));
  uVar31 = *param_1 - 1;
  uVar26 = *(ulong *)(puVar36 + 0x12);
  uVar5 = uVar31 + ((int)param_1[1] - 5);
  uVar27 = (ulong)(uint)puVar36[0x14];
  lVar28 = *(long *)(puVar36 + 0x18);
  lVar32 = *(long *)(puVar36 + 0x1a);
LAB_009c2714:
  uVar25 = (uint)uVar27;
  if (uVar25 < 0xf) {
    pbVar1 = (byte *)(uVar31 + 1);
    pbVar2 = (byte *)(uVar31 + 2);
    uVar31 = uVar31 + 2;
    uVar22 = uVar27 & 0x3f;
    uVar27 = (ulong)(uVar25 + 0x10);
    uVar26 = uVar26 + ((ulong)*pbVar1 << uVar22) + ((ulong)*pbVar2 << ((ulong)(uVar25 + 8) & 0x3f));
  }
  uVar22 = uVar26 & (1 << (ulong)(uVar10 & 0x1f)) - 1;
  while( true ) {
    lVar24 = lVar28 + uVar22 * 4;
    bVar14 = *(byte *)(lVar28 + uVar22 * 4);
    bVar13 = *(byte *)(lVar24 + 1);
    uVar15 = *(ushort *)(lVar24 + 2);
    uVar26 = uVar26 >> ((ulong)bVar13 & 0x3f);
    uVar25 = (int)uVar27 - (uint)(ulong)bVar13;
    uVar27 = (ulong)uVar25;
    uVar38 = (uint)bVar14;
    uVar33 = (uint)(ulong)uVar15;
    if (uVar38 == 0) break;
    if ((bVar14 >> 4 & 1) != 0) {
      uVar38 = uVar38 & 0xf;
      if ((bVar14 & 0xf) != 0) {
        if (uVar25 < uVar38) {
          pbVar1 = (byte *)(uVar31 + 1);
          uVar31 = uVar31 + 1;
          uVar25 = uVar25 + 8;
          uVar26 = uVar26 + ((ulong)*pbVar1 << (uVar27 & 0x3f));
        }
        uVar27 = (ulong)(uVar25 - uVar38);
        uVar25 = (uint)uVar26;
        uVar26 = uVar26 >> uVar38;
        uVar33 = uVar33 + ((1 << uVar38) - 1U & uVar25);
      }
      uVar25 = (uint)uVar27;
      if (uVar25 < 0xf) {
        pbVar1 = (byte *)(uVar31 + 1);
        uVar38 = uVar25 + 8;
        pbVar2 = (byte *)(uVar31 + 2);
        uVar31 = uVar31 + 2;
        uVar25 = uVar25 + 0x10;
        uVar26 = uVar26 + ((ulong)*pbVar1 << (uVar27 & 0x3f)) +
                          ((ulong)*pbVar2 << ((ulong)uVar38 & 0x3f));
      }
      lVar23 = (uVar26 & (1 << (ulong)(uVar9 & 0x1f)) - 1) * 4;
      lVar24 = lVar32 + lVar23;
      bVar14 = *(byte *)(lVar32 + lVar23);
      bVar13 = *(byte *)(lVar24 + 1);
      uVar15 = *(ushort *)(lVar24 + 2);
      uVar26 = uVar26 >> ((ulong)bVar13 & 0x3f);
      uVar25 = uVar25 - bVar13;
      goto joined_r0x009c28a0;
    }
    if ((bVar14 >> 6 & 1) != 0) {
      if ((bVar14 >> 5 & 1) == 0) {
        param_1[6] = (long)"invalid literal/length code";
        *puVar36 = 0x1d;
      }
      else {
        *puVar36 = 0xb;
      }
      goto LAB_009c2798;
    }
    uVar22 = (uVar26 & (1 << (ulong)(uVar38 & 0x1f)) - 1) + (ulong)uVar15;
  }
  puVar29[1] = (char)uVar15;
  puVar29 = (undefined1 *)(puVar29 + 1);
  goto LAB_009c2788;
joined_r0x009c28a0:
  uVar27 = (ulong)uVar25;
  if ((bVar14 >> 4 & 1) != 0) goto LAB_009c28d8;
  if ((bVar14 >> 6 & 1) != 0) {
    param_1[6] = (long)"invalid distance code";
    *puVar36 = 0x1d;
    goto LAB_009c2798;
  }
  lVar23 = ((uVar26 & (1 << (ulong)(bVar14 & 0x1f)) - 1) + (ulong)uVar15) * 4;
  lVar24 = lVar32 + lVar23;
  bVar14 = *(byte *)(lVar32 + lVar23);
  bVar13 = *(byte *)(lVar24 + 1);
  uVar15 = *(ushort *)(lVar24 + 2);
  uVar26 = uVar26 >> ((ulong)bVar13 & 0x3f);
  uVar25 = uVar25 - bVar13;
  goto joined_r0x009c28a0;
LAB_009c28d8:
  uVar42 = bVar14 & 0xf;
  uVar38 = uVar25;
  if (uVar25 < uVar42) {
    uVar38 = uVar25 + 8;
    uVar22 = (ulong)uVar38;
    uVar26 = uVar26 + ((ulong)*(byte *)(uVar31 + 1) << (uVar27 & 0x3f));
    if (uVar38 < uVar42) {
      pbVar1 = (byte *)(uVar31 + 2);
      uVar38 = uVar25 + 0x10;
      uVar31 = uVar31 + 2;
      uVar26 = uVar26 + ((ulong)*pbVar1 << (uVar22 & 0x3f));
    }
    else {
      uVar31 = uVar31 + 1;
    }
  }
  uVar27 = (ulong)(uVar38 - uVar42);
  uVar38 = (int)(intptr_t)puVar29 - (iVar19 - (param_2 - (int)lVar20));
  uVar25 = ((1 << (ulong)uVar42) - 1U & (uint)uVar26) + (uint)(ulong)uVar15;
  uVar26 = uVar26 >> uVar42;
  if (uVar25 <= uVar38) {
    lVar24 = (long)puVar29 - (ulong)uVar25;
    puVar41 = (undefined1 *)(puVar29);
    while( true ) {
      uVar33 = uVar33 - 3;
      puVar41[1] = *(undefined1 *)(lVar24 + 1);
      puVar29 = (undefined1 *)(puVar41 + 3);
      puVar41[2] = *(undefined1 *)(lVar24 + 2);
      puVar41[3] = *(undefined1 *)(lVar24 + 3);
      if (uVar33 < 3) break;
      lVar24 = lVar24 + 3;
      puVar41 = (undefined1 *)(puVar29);
    }
    if (uVar33 != 0) {
      puVar41[4] = *(undefined1 *)(lVar24 + 4);
      if (uVar33 == 2) {
        puVar29 = (undefined1 *)(puVar41 + 5);
        *puVar29 = *(undefined1 *)(lVar24 + 5);
      }
      else {
        puVar29 = (undefined1 *)(puVar41 + 4);
      }
    }
    goto LAB_009c2788;
  }
  uVar38 = uVar25 - uVar38;
  if ((uVar12 < uVar38) && (puVar36[0x6f8] != 0)) {
    param_1[6] = (long)"invalid distance too far back";
    *puVar36 = 0x1d;
LAB_009c2798:
    param_1[3] = (long)(puVar29 + 1);
    uVar6 = (int)uVar27 + (int)(uVar27 >> 3) * -8;
    uVar31 = uVar31 - (uVar27 >> 3);
    *param_1 = uVar31 + 1;
    if (uVar31 < uVar5) {
      *(int *)(param_1 + 1) = ((int)uVar5 - (int)uVar31) + 5;
    }
    else {
      *(int *)(param_1 + 1) = ((int)uVar5 - (int)uVar31) + 5;
    }
    *(int *)(param_1 + 4) = ((int)(intptr_t)puVar4 - (int)(intptr_t)puVar29) + 0x101;
    *(ulong *)(puVar36 + 0x12) = (1 << (ulong)(uVar6 & 0x1f)) - 1 & uVar26;
    puVar36[0x14] = uVar6;
    return;
  }
  puVar41 = (undefined1 *)(puVar29);
  if (uVar8 == 0) {
    uVar22 = (ulong)(iVar11 - uVar38);
    puVar35 = (undefined1 *)(puVar21 + uVar22);
    if (uVar33 <= uVar38) goto joined_r0x009c2cd4;
    puVar41 = (undefined1 *)(puVar29 + 1);
    uVar33 = uVar33 - uVar38;
    if (((void *)puVar41 < puVar37 + uVar22 + 0x10 && puVar37 + uVar22 < puVar29 + 0x11) || (uVar38 < 0x16))
    {
      uVar46 = (ulong)(uVar38 - 1);
      puVar41 = (undefined1 *)(puVar35 + uVar46 + 1);
      puVar40 = (undefined1 *)(puVar29);
      do {
        puVar35 = (undefined1 *)(puVar35 + 1);
        puVar40 = (undefined1 *)(puVar40 + 1);
        *puVar40 = *puVar35;
      } while (puVar35 != puVar41);
    }
    else {
      uVar42 = -(int)(intptr_t)(puVar37 + uVar22) & 0xf;
      uVar7 = (ulong)uVar42;
      if (uVar38 < uVar42) {
        uVar7 = (ulong)uVar38;
      }
      iVar44 = (int)uVar7;
      if (iVar44 == 0) {
        uVar46 = (ulong)(uVar38 - 1);
        puVar41 = (undefined1 *)(puVar29);
        uVar42 = uVar38;
      }
      else {
        puVar29[1] = puVar35[1];
        uVar42 = uVar38 - 1;
        uVar46 = (ulong)uVar42;
        puVar40 = (undefined1 *)(puVar35 + 1);
        if (iVar44 != 1) {
          puVar29[2] = puVar35[2];
          puVar41 = (undefined1 *)(puVar29 + 2);
          uVar42 = uVar38 - 2;
          puVar40 = (undefined1 *)(puVar35 + 2);
          if (iVar44 != 2) {
            puVar29[3] = puVar35[3];
            puVar41 = (undefined1 *)(puVar29 + 3);
            uVar42 = uVar38 - 3;
            puVar40 = (undefined1 *)(puVar35 + 3);
            if (iVar44 != 3) {
              puVar29[4] = puVar35[4];
              puVar41 = (undefined1 *)(puVar29 + 4);
              uVar42 = uVar38 - 4;
              puVar40 = (undefined1 *)(puVar35 + 4);
              if (iVar44 != 4) {
                puVar29[5] = puVar35[5];
                puVar41 = (undefined1 *)(puVar29 + 5);
                uVar42 = uVar38 - 5;
                puVar40 = (undefined1 *)(puVar35 + 5);
                if (iVar44 != 5) {
                  puVar29[6] = puVar35[6];
                  puVar41 = (undefined1 *)(puVar29 + 6);
                  uVar42 = uVar38 - 6;
                  puVar40 = (undefined1 *)(puVar35 + 6);
                  if (iVar44 != 6) {
                    puVar29[7] = puVar35[7];
                    puVar41 = (undefined1 *)(puVar29 + 7);
                    uVar42 = uVar38 - 7;
                    puVar40 = (undefined1 *)(puVar35 + 7);
                    if (iVar44 != 7) {
                      puVar29[8] = puVar35[8];
                      puVar41 = (undefined1 *)(puVar29 + 8);
                      uVar42 = uVar38 - 8;
                      puVar40 = (undefined1 *)(puVar35 + 8);
                      if (iVar44 != 8) {
                        puVar29[9] = puVar35[9];
                        puVar41 = (undefined1 *)(puVar29 + 9);
                        uVar42 = uVar38 - 9;
                        puVar40 = (undefined1 *)(puVar35 + 9);
                        if (iVar44 != 9) {
                          puVar29[10] = puVar35[10];
                          puVar41 = (undefined1 *)(puVar29 + 10);
                          uVar42 = uVar38 - 10;
                          puVar40 = (undefined1 *)(puVar35 + 10);
                          if (iVar44 != 10) {
                            puVar29[0xb] = puVar35[0xb];
                            puVar41 = (undefined1 *)(puVar29 + 0xb);
                            uVar42 = uVar38 - 0xb;
                            puVar40 = (undefined1 *)(puVar35 + 0xb);
                            if (iVar44 != 0xb) {
                              puVar29[0xc] = puVar35[0xc];
                              puVar41 = (undefined1 *)(puVar29 + 0xc);
                              uVar42 = uVar38 - 0xc;
                              puVar40 = (undefined1 *)(puVar35 + 0xc);
                              if (iVar44 != 0xc) {
                                puVar29[0xd] = puVar35[0xd];
                                puVar41 = (undefined1 *)(puVar29 + 0xd);
                                uVar42 = uVar38 - 0xd;
                                puVar40 = (undefined1 *)(puVar35 + 0xd);
                                if (iVar44 != 0xd) {
                                  puVar29[0xe] = puVar35[0xe];
                                  puVar41 = (undefined1 *)(puVar29 + 0xe);
                                  uVar42 = uVar38 - 0xe;
                                  puVar40 = (undefined1 *)(puVar35 + 0xe);
                                  if (iVar44 == 0xf) {
                                    puVar29[0xf] = puVar35[0xf];
                                    puVar35 = (undefined1 *)(puVar35 + 0xf);
                                    puVar41 = (undefined1 *)(puVar29 + 0xf);
                                    uVar42 = uVar38 - 0xf;
                                    goto LAB_009c2b4c;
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
        puVar35 = (undefined1 *)(puVar40);
      }
LAB_009c2b4c:
      uVar45 = ((uVar38 - iVar44) - 0x10 >> 4) + 1;
      uVar17 = uVar45 * 0x10;
      if (0xe < (uint)((int)uVar46 - iVar44)) {
        uVar39 = 0;
        puVar30 = (undefined8 *)(puVar37 + uVar7 + uVar22);
        local_28 = (undefined8 *)(puVar29 + uVar7 + 1);
        do {
          uVar39 = uVar39 + 1;
          uVar47 = *puVar30;
          local_28[1] = (undefined8)(puVar30[1]);
          *local_28 = (undefined8)(uVar47);
          puVar30 = (undefined8 *)(puVar30 + 2);
          local_28 = (undefined8 *)(local_28 + 2);
        } while (uVar39 < uVar45);
        uVar42 = uVar42 + uVar45 * -0x10;
        puVar41 = (undefined1 *)(puVar41 + uVar17);
        puVar35 = (undefined1 *)(puVar35 + uVar17);
        if (uVar17 == uVar38 - iVar44) goto LAB_009c2cc4;
      }
      puVar41[1] = puVar35[1];
      if ((((((uVar42 != 1) && (puVar41[2] = puVar35[2], uVar42 != 2)) &&
            (puVar41[3] = puVar35[3], uVar42 != 3)) &&
           ((puVar41[4] = puVar35[4], uVar42 != 4 && (puVar41[5] = puVar35[5], uVar42 != 5)))) &&
          ((puVar41[6] = puVar35[6], uVar42 != 6 &&
           ((puVar41[7] = puVar35[7], uVar42 != 7 && (puVar41[8] = puVar35[8], uVar42 != 8)))))) &&
         ((puVar41[9] = puVar35[9], uVar42 != 9 &&
          ((((puVar41[10] = puVar35[10], uVar42 != 10 &&
             (puVar41[0xb] = puVar35[0xb], uVar42 != 0xb)) &&
            (puVar41[0xc] = puVar35[0xc], uVar42 != 0xc)) &&
           ((puVar41[0xd] = puVar35[0xd], uVar42 != 0xd &&
            (puVar41[0xe] = puVar35[0xe], uVar42 != 0xe)))))))) {
        puVar41[0xf] = puVar35[0xf];
      }
    }
LAB_009c2cc4:
    puVar41 = (undefined1 *)(puVar29 + uVar46 + 1);
    puVar35 = (undefined1 *)(puVar29 + uVar46 + 1 + -(ulong)uVar25);
  }
  else if (uVar8 < uVar38) {
    uVar42 = uVar38 - uVar8;
    uVar22 = (ulong)((uVar8 + iVar11) - uVar38);
    puVar35 = (undefined1 *)(puVar21 + uVar22);
    if (uVar42 < uVar33) {
      uVar33 = uVar33 - uVar42;
      if ((puVar29 + 1 < puVar37 + uVar22 + 0x10 && puVar37 + uVar22 < puVar29 + 0x11) ||
         (uVar42 < 0x16)) {
        puVar41 = (undefined1 *)(puVar35 + (ulong)(uVar42 - 1) + 1);
        puVar40 = (undefined1 *)(puVar29);
        do {
          puVar35 = (undefined1 *)(puVar35 + 1);
          puVar40 = (undefined1 *)(puVar40 + 1);
          *puVar40 = *puVar35;
        } while (puVar35 != puVar41);
      }
      else {
        uVar38 = -(int)(intptr_t)(puVar37 + uVar22) & 0xf;
        if (uVar42 < uVar38) {
          uVar38 = uVar42;
        }
        if (uVar38 == 0) {
          puVar40 = (undefined1 *)(puVar35);
          uVar45 = uVar42;
        }
        else {
          puVar29[1] = puVar35[1];
          puVar41 = (undefined1 *)(puVar29 + 1);
          puVar40 = (undefined1 *)(puVar35 + 1);
          uVar45 = uVar42 - 1;
          if (uVar38 != 1) {
            puVar29[2] = puVar35[2];
            puVar41 = (undefined1 *)(puVar29 + 2);
            puVar40 = (undefined1 *)(puVar35 + 2);
            uVar45 = uVar42 - 2;
            if (uVar38 != 2) {
              puVar29[3] = puVar35[3];
              puVar41 = (undefined1 *)(puVar29 + 3);
              puVar40 = (undefined1 *)(puVar35 + 3);
              uVar45 = uVar42 - 3;
              if (uVar38 != 3) {
                puVar29[4] = puVar35[4];
                puVar41 = (undefined1 *)(puVar29 + 4);
                puVar40 = (undefined1 *)(puVar35 + 4);
                uVar45 = uVar42 - 4;
                if (uVar38 != 4) {
                  puVar29[5] = puVar35[5];
                  puVar41 = (undefined1 *)(puVar29 + 5);
                  puVar40 = (undefined1 *)(puVar35 + 5);
                  uVar45 = uVar42 - 5;
                  if (uVar38 != 5) {
                    puVar29[6] = puVar35[6];
                    puVar41 = (undefined1 *)(puVar29 + 6);
                    puVar40 = (undefined1 *)(puVar35 + 6);
                    uVar45 = uVar42 - 6;
                    if (uVar38 != 6) {
                      puVar29[7] = puVar35[7];
                      puVar41 = (undefined1 *)(puVar29 + 7);
                      puVar40 = (undefined1 *)(puVar35 + 7);
                      uVar45 = uVar42 - 7;
                      if (uVar38 != 7) {
                        puVar29[8] = puVar35[8];
                        puVar41 = (undefined1 *)(puVar29 + 8);
                        puVar40 = (undefined1 *)(puVar35 + 8);
                        uVar45 = uVar42 - 8;
                        if (uVar38 != 8) {
                          puVar29[9] = puVar35[9];
                          puVar41 = (undefined1 *)(puVar29 + 9);
                          puVar40 = (undefined1 *)(puVar35 + 9);
                          uVar45 = uVar42 - 9;
                          if (uVar38 != 9) {
                            puVar29[10] = puVar35[10];
                            puVar41 = (undefined1 *)(puVar29 + 10);
                            puVar40 = (undefined1 *)(puVar35 + 10);
                            uVar45 = uVar42 - 10;
                            if (uVar38 != 10) {
                              puVar29[0xb] = puVar35[0xb];
                              puVar41 = (undefined1 *)(puVar29 + 0xb);
                              puVar40 = (undefined1 *)(puVar35 + 0xb);
                              uVar45 = uVar42 - 0xb;
                              if (uVar38 != 0xb) {
                                puVar29[0xc] = puVar35[0xc];
                                puVar41 = (undefined1 *)(puVar29 + 0xc);
                                puVar40 = (undefined1 *)(puVar35 + 0xc);
                                uVar45 = uVar42 - 0xc;
                                if (uVar38 != 0xc) {
                                  puVar29[0xd] = puVar35[0xd];
                                  puVar41 = (undefined1 *)(puVar29 + 0xd);
                                  puVar40 = (undefined1 *)(puVar35 + 0xd);
                                  uVar45 = uVar42 - 0xd;
                                  if (uVar38 != 0xd) {
                                    puVar29[0xe] = puVar35[0xe];
                                    puVar41 = (undefined1 *)(puVar29 + 0xe);
                                    puVar40 = (undefined1 *)(puVar35 + 0xe);
                                    uVar45 = uVar42 - 0xe;
                                    if (uVar38 == 0xf) {
                                      puVar29[0xf] = puVar35[0xf];
                                      puVar41 = (undefined1 *)(puVar29 + 0xf);
                                      puVar40 = (undefined1 *)(puVar35 + 0xf);
                                      uVar45 = uVar42 - 0xf;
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
        uVar17 = ((uVar42 - uVar38) - 0x10 >> 4) + 1;
        uVar39 = uVar17 * 0x10;
        if (0xe < (uVar42 - 1) - uVar38) {
          uVar34 = 0;
          puVar30 = (undefined8 *)(puVar37 + uVar38 + uVar22);
          local_20 = (undefined8 *)(puVar29 + (ulong)uVar38 + 1);
          do {
            uVar34 = uVar34 + 1;
            uVar47 = *puVar30;
            local_20[1] = (undefined8)(puVar30[1]);
            *local_20 = (undefined8)(uVar47);
            puVar30 = (undefined8 *)(puVar30 + 2);
            local_20 = (undefined8 *)(local_20 + 2);
          } while (uVar34 < uVar17);
          uVar45 = uVar45 + uVar17 * -0x10;
          puVar41 = (undefined1 *)(puVar41 + uVar39);
          puVar40 = (undefined1 *)(puVar40 + uVar39);
          if (uVar39 == uVar42 - uVar38) goto LAB_009c3174;
        }
        puVar41[1] = puVar40[1];
        if (((((uVar45 != 1) && (puVar41[2] = puVar40[2], uVar45 != 2)) &&
             (puVar41[3] = puVar40[3], uVar45 != 3)) &&
            ((((puVar41[4] = puVar40[4], uVar45 != 4 && (puVar41[5] = puVar40[5], uVar45 != 5)) &&
              ((puVar41[6] = puVar40[6], uVar45 != 6 &&
               ((puVar41[7] = puVar40[7], uVar45 != 7 && (puVar41[8] = puVar40[8], uVar45 != 8))))))
             && (puVar41[9] = puVar40[9], uVar45 != 9)))) &&
           ((((puVar41[10] = puVar40[10], uVar45 != 10 &&
              (puVar41[0xb] = puVar40[0xb], uVar45 != 0xb)) &&
             (puVar41[0xc] = puVar40[0xc], uVar45 != 0xc)) &&
            ((puVar41[0xd] = puVar40[0xd], uVar45 != 0xd &&
             (puVar41[0xe] = puVar40[0xe], uVar45 != 0xe)))))) {
          puVar41[0xf] = puVar40[0xf];
        }
      }
LAB_009c3174:
      uVar22 = (ulong)(uVar42 - 1);
      puVar40 = (undefined1 *)(puVar29 + uVar22 + 1);
      puVar41 = (undefined1 *)(puVar40);
      puVar35 = (undefined1 *)(puVar21);
      if (uVar8 < uVar33) {
        uVar33 = uVar33 - uVar8;
        if ((puVar29 + uVar22 + 2 < puVar37 + 0x10 && (void *)puVar37 < puVar29 + uVar22 + 0x12) ||
           (uVar8 < 0x16)) {
          puVar29 = (undefined1 *)(puVar40);
          puVar41 = (undefined1 *)(puVar21);
          do {
            puVar41 = (undefined1 *)(puVar41 + 1);
            puVar29 = (undefined1 *)(puVar29 + 1);
            *puVar29 = *puVar41;
          } while (puVar41 != puVar37 + uVar18);
        }
        else {
          if (uVar6 == 0) {
            uVar38 = uVar8;
          }
          else {
            puVar40[1] = *puVar37;
            if (uVar6 == 1) {
              puVar41 = (undefined1 *)(puVar40 + 1);
              puVar35 = (undefined1 *)(puVar37);
              uVar38 = uVar18;
            }
            else {
              puVar40[2] = puVar37[1];
              puVar41 = (undefined1 *)(puVar40 + 2);
              puVar35 = (undefined1 *)(puVar37 + 1);
              uVar38 = uVar8 - 2;
              if (uVar6 != 2) {
                puVar40[3] = puVar37[2];
                puVar41 = (undefined1 *)(puVar40 + 3);
                puVar35 = (undefined1 *)(puVar37 + 2);
                uVar38 = uVar8 - 3;
                if (uVar6 != 3) {
                  puVar40[4] = puVar37[3];
                  puVar41 = (undefined1 *)(puVar40 + 4);
                  puVar35 = (undefined1 *)(puVar37 + 3);
                  uVar38 = uVar8 - 4;
                  if (uVar6 != 4) {
                    puVar40[5] = puVar37[4];
                    puVar41 = (undefined1 *)(puVar40 + 5);
                    puVar35 = (undefined1 *)(puVar37 + 4);
                    uVar38 = uVar8 - 5;
                    if (uVar6 != 5) {
                      puVar40[6] = puVar37[5];
                      puVar41 = (undefined1 *)(puVar40 + 6);
                      puVar35 = (undefined1 *)(puVar37 + 5);
                      uVar38 = uVar8 - 6;
                      if (uVar6 != 6) {
                        puVar40[7] = puVar37[6];
                        puVar41 = (undefined1 *)(puVar40 + 7);
                        puVar35 = (undefined1 *)(puVar37 + 6);
                        uVar38 = uVar8 - 7;
                        if (uVar6 != 7) {
                          puVar40[8] = puVar37[7];
                          puVar41 = (undefined1 *)(puVar40 + 8);
                          puVar35 = (undefined1 *)(puVar37 + 7);
                          uVar38 = uVar8 - 8;
                          if (uVar6 != 8) {
                            puVar40[9] = puVar37[8];
                            puVar41 = (undefined1 *)(puVar40 + 9);
                            puVar35 = (undefined1 *)(puVar37 + 8);
                            uVar38 = uVar8 - 9;
                            if (uVar6 != 9) {
                              puVar40[10] = puVar37[9];
                              puVar41 = (undefined1 *)(puVar40 + 10);
                              puVar35 = (undefined1 *)(puVar37 + 9);
                              uVar38 = uVar8 - 10;
                              if (uVar6 != 10) {
                                puVar40[0xb] = puVar37[10];
                                puVar41 = (undefined1 *)(puVar40 + 0xb);
                                puVar35 = (undefined1 *)(puVar37 + 10);
                                uVar38 = uVar8 - 0xb;
                                if (uVar6 != 0xb) {
                                  puVar40[0xc] = puVar37[0xb];
                                  puVar41 = (undefined1 *)(puVar40 + 0xc);
                                  puVar35 = (undefined1 *)(puVar37 + 0xb);
                                  uVar38 = uVar8 - 0xc;
                                  if (uVar6 != 0xc) {
                                    puVar40[0xd] = puVar37[0xc];
                                    puVar41 = (undefined1 *)(puVar40 + 0xd);
                                    puVar35 = (undefined1 *)(puVar37 + 0xc);
                                    uVar38 = uVar8 - 0xd;
                                    if (uVar6 != 0xd) {
                                      puVar40[0xe] = puVar37[0xd];
                                      puVar41 = (undefined1 *)(puVar40 + 0xe);
                                      puVar35 = (undefined1 *)(puVar37 + 0xd);
                                      uVar38 = uVar8 - 0xe;
                                      if (uVar6 == 0xf) {
                                        puVar40[0xf] = puVar37[0xe];
                                        puVar41 = (undefined1 *)(puVar40 + 0xf);
                                        puVar35 = (undefined1 *)(puVar37 + 0xe);
                                        uVar38 = uVar8 - 0xf;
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
          if (0xe < uVar18 - uVar6) {
            uVar42 = 0;
            puVar30 = (undefined8 *)(puVar29 + (ulong)uVar6 + 2 + uVar22);
            puVar43 = (undefined8 *)(puVar37 + uVar6);
            do {
              uVar47 = *puVar43;
              uVar42 = uVar42 + 1;
              puVar30[1] = (undefined8)(puVar43[1]);
              *puVar30 = (undefined8)(uVar47);
              puVar30 = (undefined8 *)(puVar30 + 2);
              puVar43 = (undefined8 *)(puVar43 + 2);
            } while (uVar42 < uVar3);
            uVar38 = uVar38 + uVar3 * -0x10;
            puVar41 = (undefined1 *)(puVar41 + uVar16);
            puVar35 = (undefined1 *)(puVar35 + uVar16);
            if (uVar16 == uVar8 - uVar6) goto LAB_009c3498;
          }
          puVar41[1] = puVar35[1];
          if ((((uVar38 != 1) && (puVar41[2] = puVar35[2], uVar38 != 2)) &&
              (puVar41[3] = puVar35[3], uVar38 != 3)) &&
             ((((puVar41[4] = puVar35[4], uVar38 != 4 && (puVar41[5] = puVar35[5], uVar38 != 5)) &&
               ((puVar41[6] = puVar35[6], uVar38 != 6 &&
                ((puVar41[7] = puVar35[7], uVar38 != 7 && (puVar41[8] = puVar35[8], uVar38 != 8)))))
               ) && ((puVar41[9] = puVar35[9], uVar38 != 9 &&
                     ((((puVar41[10] = puVar35[10], uVar38 != 10 &&
                        (puVar41[0xb] = puVar35[0xb], uVar38 != 0xb)) &&
                       (puVar41[0xc] = puVar35[0xc], uVar38 != 0xc)) &&
                      ((puVar41[0xd] = puVar35[0xd], uVar38 != 0xd &&
                       (puVar41[0xe] = puVar35[0xe], uVar38 != 0xe)))))))))) {
            puVar41[0xf] = puVar35[0xf];
          }
        }
LAB_009c3498:
        puVar41 = (undefined1 *)(puVar40 + (ulong)uVar18 + 1);
        puVar35 = (undefined1 *)(puVar40 + (ulong)uVar18 + 1 + -(ulong)uVar25);
      }
    }
  }
  else {
    uVar22 = (ulong)(uVar8 - uVar38);
    puVar35 = (undefined1 *)(puVar21 + uVar22);
    if (uVar38 < uVar33) {
      uVar33 = uVar33 - uVar38;
      if ((puVar29 + 1 < puVar37 + uVar22 + 0x10 && puVar37 + uVar22 < puVar29 + 0x11) ||
         (uVar38 < 0x16)) {
        uVar46 = (ulong)(uVar38 - 1);
        puVar41 = (undefined1 *)(puVar35 + uVar46 + 1);
        puVar40 = (undefined1 *)(puVar29);
        do {
          puVar35 = (undefined1 *)(puVar35 + 1);
          puVar40 = (undefined1 *)(puVar40 + 1);
          *puVar40 = *puVar35;
        } while (puVar35 != puVar41);
      }
      else {
        uVar42 = -(int)(intptr_t)(puVar37 + uVar22) & 0xf;
        uVar7 = (ulong)uVar42;
        if (uVar38 < uVar42) {
          uVar7 = (ulong)uVar38;
        }
        iVar44 = (int)uVar7;
        if (iVar44 == 0) {
          uVar46 = (ulong)(uVar38 - 1);
          puVar40 = (undefined1 *)(puVar35);
          uVar42 = uVar38;
        }
        else {
          puVar29[1] = puVar35[1];
          uVar46 = (ulong)(uVar38 - 1);
          puVar41 = (undefined1 *)(puVar29 + 1);
          puVar40 = (undefined1 *)(puVar35 + 1);
          uVar42 = uVar38 - 1;
          if (iVar44 != 1) {
            puVar29[2] = puVar35[2];
            puVar41 = (undefined1 *)(puVar29 + 2);
            puVar40 = (undefined1 *)(puVar35 + 2);
            uVar42 = uVar38 - 2;
            if (iVar44 != 2) {
              puVar29[3] = puVar35[3];
              puVar41 = (undefined1 *)(puVar29 + 3);
              puVar40 = (undefined1 *)(puVar35 + 3);
              uVar42 = uVar38 - 3;
              if (iVar44 != 3) {
                puVar29[4] = puVar35[4];
                puVar41 = (undefined1 *)(puVar29 + 4);
                puVar40 = (undefined1 *)(puVar35 + 4);
                uVar42 = uVar38 - 4;
                if (iVar44 != 4) {
                  puVar29[5] = puVar35[5];
                  puVar41 = (undefined1 *)(puVar29 + 5);
                  puVar40 = (undefined1 *)(puVar35 + 5);
                  uVar42 = uVar38 - 5;
                  if (iVar44 != 5) {
                    puVar29[6] = puVar35[6];
                    puVar41 = (undefined1 *)(puVar29 + 6);
                    puVar40 = (undefined1 *)(puVar35 + 6);
                    uVar42 = uVar38 - 6;
                    if (iVar44 != 6) {
                      puVar29[7] = puVar35[7];
                      puVar41 = (undefined1 *)(puVar29 + 7);
                      puVar40 = (undefined1 *)(puVar35 + 7);
                      uVar42 = uVar38 - 7;
                      if (iVar44 != 7) {
                        puVar29[8] = puVar35[8];
                        puVar41 = (undefined1 *)(puVar29 + 8);
                        puVar40 = (undefined1 *)(puVar35 + 8);
                        uVar42 = uVar38 - 8;
                        if (iVar44 != 8) {
                          puVar29[9] = puVar35[9];
                          puVar41 = (undefined1 *)(puVar29 + 9);
                          puVar40 = (undefined1 *)(puVar35 + 9);
                          uVar42 = uVar38 - 9;
                          if (iVar44 != 9) {
                            puVar29[10] = puVar35[10];
                            puVar41 = (undefined1 *)(puVar29 + 10);
                            puVar40 = (undefined1 *)(puVar35 + 10);
                            uVar42 = uVar38 - 10;
                            if (iVar44 != 10) {
                              puVar29[0xb] = puVar35[0xb];
                              puVar41 = (undefined1 *)(puVar29 + 0xb);
                              puVar40 = (undefined1 *)(puVar35 + 0xb);
                              uVar42 = uVar38 - 0xb;
                              if (iVar44 != 0xb) {
                                puVar29[0xc] = puVar35[0xc];
                                puVar41 = (undefined1 *)(puVar29 + 0xc);
                                puVar40 = (undefined1 *)(puVar35 + 0xc);
                                uVar42 = uVar38 - 0xc;
                                if (iVar44 != 0xc) {
                                  puVar29[0xd] = puVar35[0xd];
                                  puVar41 = (undefined1 *)(puVar29 + 0xd);
                                  puVar40 = (undefined1 *)(puVar35 + 0xd);
                                  uVar42 = uVar38 - 0xd;
                                  if (iVar44 != 0xd) {
                                    puVar29[0xe] = puVar35[0xe];
                                    puVar41 = (undefined1 *)(puVar29 + 0xe);
                                    puVar40 = (undefined1 *)(puVar35 + 0xe);
                                    uVar42 = uVar38 - 0xe;
                                    if (iVar44 == 0xf) {
                                      puVar29[0xf] = puVar35[0xf];
                                      puVar41 = (undefined1 *)(puVar29 + 0xf);
                                      puVar40 = (undefined1 *)(puVar35 + 0xf);
                                      uVar42 = uVar38 - 0xf;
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
        uVar45 = ((uVar38 - iVar44) - 0x10 >> 4) + 1;
        uVar17 = uVar45 * 0x10;
        if (0xe < (uint)((int)uVar46 - iVar44)) {
          uVar39 = 0;
          puVar30 = (undefined8 *)(puVar37 + uVar7 + uVar22);
          local_28 = (undefined8 *)(puVar29 + uVar7 + 1);
          do {
            uVar39 = uVar39 + 1;
            uVar47 = *puVar30;
            local_28[1] = (undefined8)(puVar30[1]);
            *local_28 = (undefined8)(uVar47);
            puVar30 = (undefined8 *)(puVar30 + 2);
            local_28 = (undefined8 *)(local_28 + 2);
          } while (uVar39 < uVar45);
          uVar42 = uVar42 + uVar45 * -0x10;
          puVar41 = (undefined1 *)(puVar41 + uVar17);
          puVar40 = (undefined1 *)(puVar40 + uVar17);
          if (uVar17 == uVar38 - iVar44) goto LAB_009c2cc4;
        }
        puVar41[1] = puVar40[1];
        if (((((((uVar42 != 1) && (puVar41[2] = puVar40[2], uVar42 != 2)) &&
               (puVar41[3] = puVar40[3], uVar42 != 3)) &&
              ((puVar41[4] = puVar40[4], uVar42 != 4 && (puVar41[5] = puVar40[5], uVar42 != 5)))) &&
             (puVar41[6] = puVar40[6], uVar42 != 6)) &&
            (((puVar41[7] = puVar40[7], uVar42 != 7 && (puVar41[8] = puVar40[8], uVar42 != 8)) &&
             ((puVar41[9] = puVar40[9], uVar42 != 9 &&
              (((puVar41[10] = puVar40[10], uVar42 != 10 &&
                (puVar41[0xb] = puVar40[0xb], uVar42 != 0xb)) &&
               (puVar41[0xc] = puVar40[0xc], uVar42 != 0xc)))))))) &&
           ((puVar41[0xd] = puVar40[0xd], uVar42 != 0xd &&
            (puVar41[0xe] = puVar40[0xe], uVar42 != 0xe)))) {
          puVar41[0xf] = puVar40[0xf];
        }
      }
      goto LAB_009c2cc4;
    }
  }
joined_r0x009c2cd4:
  for (; puVar29 = (undefined1 *)(puVar41, 2 < uVar33); uVar33 = uVar33 - 3) {
    puVar29[1] = puVar35[1];
    puVar29[2] = puVar35[2];
    puVar29[3] = puVar35[3];
    puVar41 = (undefined1 *)(puVar29 + 3);
    puVar35 = (undefined1 *)(puVar35 + 3);
  }
  if (uVar33 != 0) {
    puVar29[1] = puVar35[1];
    if (uVar33 == 2) {
      puVar29 = (undefined1 *)(puVar29 + 2);
      *puVar29 = puVar35[2];
    }
    else {
      puVar29 = (undefined1 *)(puVar29 + 1);
    }
  }
LAB_009c2788:
  if (((void *)puVar4 <= (void *)puVar29) || (uVar5 <= uVar31)) goto LAB_009c2798;
  goto LAB_009c2714;
}

static lift_fn_register lift_reg_lift_c_FUN_009c2608_8c2608(0x8c2608UL, (void *)static_cast<void (*)(long *, int)>(&lift_c_FUN_009c2608));
