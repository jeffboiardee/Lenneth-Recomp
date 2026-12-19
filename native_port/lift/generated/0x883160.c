#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertAI88ToFormat @ 0x883160

/* cocos2d_Texture2D_convertAI88ToFormat(unsigned char const*, long,
   cocos2d::Texture2D::PixelFormat, unsigned char**, long*) */

undefined8
cocos2d_Texture2D_convertAI88ToFormat(byte *param_1,ulong param_2,undefined4 param_3,undefined8 *param_4,size_t *param_5)

{
  uint uVar1;
  uint3 uVar2;
  byte *pbVar11;
  byte *pbVar10;
  byte *pbVar9;
  byte *pbVar8;
  byte *pbVar7;
  byte *pbVar6;
  byte *pbVar5;
  byte *pbVar4;
  byte *pbVar3;
  byte *pbVar13;
  byte *pbVar12;
  undefined8 uVar14;
  ushort *puVar15;
  ulong uVar16;
  long lVar17;
  ulong uVar18;
  ushort *puVar19;
  ulong uVar20;
  long lVar21;
  size_t sVar22;
  byte bVar23;
  byte bVar24;
  byte bVar25;
  byte bVar26;
  byte bVar27;
  byte bVar28;
  byte bVar29;
  byte bVar30;
  byte bVar31;
  byte bVar32;
  byte bVar33;
  byte bVar36;
  byte bVar37;
  byte bVar38;
  byte bVar39;
  byte bVar40;
  int iVar34;
  byte bVar41;
  byte bVar42;
  byte bVar43;
  byte bVar44;
  uint6 uVar35;
  byte bVar45;
  byte bVar46;
  byte bVar47;
  byte bVar48;
  uint6 uVar49;
  ulong uVar50;
  byte bVar51;
  byte bVar52;
  byte bVar53;
  byte bVar54;
  byte bVar55;
  byte bVar56;
  byte bVar57;
  byte bVar58;
  short sVar59;
  int iVar60;
  short sVar61;
  short sVar62;
  short sVar63;
  
  switch(param_3) {
  case 2:
    sVar22 = param_2 * 2;
    *param_5 = sVar22;
    pbVar11 = (byte *)(malloc(sVar22));
    *param_4 = (undefined8)(pbVar11);
    if (0 < (long)(param_2 - 1)) {
      uVar16 = (param_2 - 2 >> 1) + 1;
      pbVar10 = (byte *)(pbVar11);
      if (uVar16 < 0x11) {
        lVar17 = 0;
      }
      else if ((pbVar11 < param_1 + (param_2 & 0xfffffffffffffffe)) &&
              (param_1 < pbVar11 + (sVar22 - 4 & 0xfffffffffffffffc) + 4)) {
        lVar17 = 0;
      }
      else {
        uVar18 = 0x10;
        if ((uVar16 & 0xf) != 0) {
          uVar18 = uVar16 & 0xf;
        }
        lVar21 = uVar16 - uVar18;
        pbVar10 = (byte *)(pbVar11 + lVar21 * 4);
        lVar17 = lVar21 * 2;
        pbVar9 = (byte *)(param_1);
        do {
          bVar31 = *pbVar9;
          bVar33 = pbVar9[1];
          bVar23 = pbVar9[2];
          bVar37 = pbVar9[3];
          bVar24 = pbVar9[4];
          bVar39 = pbVar9[5];
          bVar25 = pbVar9[6];
          bVar41 = pbVar9[7];
          bVar26 = pbVar9[8];
          bVar43 = pbVar9[9];
          bVar27 = pbVar9[10];
          bVar45 = pbVar9[0xb];
          bVar28 = pbVar9[0xc];
          bVar47 = pbVar9[0xd];
          bVar32 = pbVar9[0xe];
          bVar48 = pbVar9[0xf];
          bVar36 = pbVar9[0x10];
          bVar51 = pbVar9[0x11];
          bVar38 = pbVar9[0x12];
          bVar52 = pbVar9[0x13];
          bVar40 = pbVar9[0x14];
          bVar53 = pbVar9[0x15];
          bVar42 = pbVar9[0x16];
          bVar54 = pbVar9[0x17];
          bVar44 = pbVar9[0x18];
          bVar55 = pbVar9[0x19];
          bVar46 = pbVar9[0x1a];
          bVar56 = pbVar9[0x1b];
          bVar29 = pbVar9[0x1c];
          bVar57 = pbVar9[0x1d];
          bVar30 = pbVar9[0x1e];
          bVar58 = pbVar9[0x1f];
          pbVar9 = (byte *)(pbVar9 + 0x20);
          lVar21 = lVar21 + -0x10;
          *pbVar11 = bVar31;
          pbVar11[1] = bVar31;
          pbVar11[2] = bVar31;
          pbVar11[3] = bVar33;
          pbVar11[4] = bVar23;
          pbVar11[5] = bVar23;
          pbVar11[6] = bVar23;
          pbVar11[7] = bVar37;
          pbVar11[8] = bVar24;
          pbVar11[9] = bVar24;
          pbVar11[10] = bVar24;
          pbVar11[0xb] = bVar39;
          pbVar11[0xc] = bVar25;
          pbVar11[0xd] = bVar25;
          pbVar11[0xe] = bVar25;
          pbVar11[0xf] = bVar41;
          pbVar11[0x10] = bVar26;
          pbVar11[0x11] = bVar26;
          pbVar11[0x12] = bVar26;
          pbVar11[0x13] = bVar43;
          pbVar11[0x14] = bVar27;
          pbVar11[0x15] = bVar27;
          pbVar11[0x16] = bVar27;
          pbVar11[0x17] = bVar45;
          pbVar11[0x18] = bVar28;
          pbVar11[0x19] = bVar28;
          pbVar11[0x1a] = bVar28;
          pbVar11[0x1b] = bVar47;
          pbVar11[0x1c] = bVar32;
          pbVar11[0x1d] = bVar32;
          pbVar11[0x1e] = bVar32;
          pbVar11[0x1f] = bVar48;
          pbVar11[0x20] = bVar36;
          pbVar11[0x21] = bVar36;
          pbVar11[0x22] = bVar36;
          pbVar11[0x23] = bVar51;
          pbVar11[0x24] = bVar38;
          pbVar11[0x25] = bVar38;
          pbVar11[0x26] = bVar38;
          pbVar11[0x27] = bVar52;
          pbVar11[0x28] = bVar40;
          pbVar11[0x29] = bVar40;
          pbVar11[0x2a] = bVar40;
          pbVar11[0x2b] = bVar53;
          pbVar11[0x2c] = bVar42;
          pbVar11[0x2d] = bVar42;
          pbVar11[0x2e] = bVar42;
          pbVar11[0x2f] = bVar54;
          pbVar11[0x30] = bVar44;
          pbVar11[0x31] = bVar44;
          pbVar11[0x32] = bVar44;
          pbVar11[0x33] = bVar55;
          pbVar11[0x34] = bVar46;
          pbVar11[0x35] = bVar46;
          pbVar11[0x36] = bVar46;
          pbVar11[0x37] = bVar56;
          pbVar11[0x38] = bVar29;
          pbVar11[0x39] = bVar29;
          pbVar11[0x3a] = bVar29;
          pbVar11[0x3b] = bVar57;
          pbVar11[0x3c] = bVar30;
          pbVar11[0x3d] = bVar30;
          pbVar11[0x3e] = bVar30;
          pbVar11[0x3f] = bVar58;
          pbVar11 = (byte *)(pbVar11 + 0x40);
        } while (lVar21 != 0);
      }
      do {
        pbVar11 = (byte *)(param_1 + lVar17);
        lVar17 = lVar17 + 2;
        *pbVar10 = *pbVar11;
        pbVar10[1] = *pbVar11;
        pbVar10[2] = *pbVar11;
        pbVar10[3] = pbVar11[1];
        pbVar10 = (byte *)(pbVar10 + 4);
      } while (lVar17 < (long)(param_2 - 1));
    }
    uVar14 = 2;
    break;
  case 3:
    uVar16 = param_2;
    if ((long)param_2 < 0) {
      uVar16 = param_2 + 1;
    }
    sVar22 = (uVar16 & 0xfffffffffffffffe) + ((long)uVar16 >> 1);
    *param_5 = sVar22;
    pbVar11 = (byte *)(malloc(sVar22));
    *param_4 = (undefined8)(pbVar11);
    if (0 < (long)(param_2 - 1)) {
      uVar18 = param_2 - 2 >> 1;
      uVar16 = uVar18 + 1;
      pbVar10 = (byte *)(pbVar11);
      if (uVar16 < 0x11) {
        lVar17 = 0;
      }
      else if ((pbVar11 < param_1 + (param_2 - 2 | 1)) && (param_1 < pbVar11 + uVar18 * 3 + 3)) {
        lVar17 = 0;
      }
      else {
        uVar18 = 0x10;
        if ((uVar16 & 0xf) != 0) {
          uVar18 = uVar16 & 0xf;
        }
        lVar21 = uVar16 - uVar18;
        lVar17 = lVar21 * 2;
        pbVar10 = (byte *)(pbVar11 + lVar21 * 3);
        pbVar9 = (byte *)(param_1);
        do {
          bVar31 = *pbVar9;
          bVar23 = pbVar9[2];
          bVar24 = pbVar9[4];
          bVar25 = pbVar9[6];
          bVar26 = pbVar9[8];
          bVar27 = pbVar9[10];
          bVar28 = pbVar9[0xc];
          bVar32 = pbVar9[0xe];
          bVar36 = pbVar9[0x10];
          bVar38 = pbVar9[0x12];
          bVar40 = pbVar9[0x14];
          bVar42 = pbVar9[0x16];
          bVar44 = pbVar9[0x18];
          bVar46 = pbVar9[0x1a];
          bVar29 = pbVar9[0x1c];
          bVar30 = pbVar9[0x1e];
          pbVar9 = (byte *)(pbVar9 + 0x20);
          lVar21 = lVar21 + -0x10;
          *pbVar11 = bVar31;
          pbVar11[1] = bVar31;
          pbVar11[2] = bVar31;
          pbVar11[3] = bVar23;
          pbVar11[4] = bVar23;
          pbVar11[5] = bVar23;
          pbVar11[6] = bVar24;
          pbVar11[7] = bVar24;
          pbVar11[8] = bVar24;
          pbVar11[9] = bVar25;
          pbVar11[10] = bVar25;
          pbVar11[0xb] = bVar25;
          pbVar11[0xc] = bVar26;
          pbVar11[0xd] = bVar26;
          pbVar11[0xe] = bVar26;
          pbVar11[0xf] = bVar27;
          pbVar11[0x10] = bVar27;
          pbVar11[0x11] = bVar27;
          pbVar11[0x12] = bVar28;
          pbVar11[0x13] = bVar28;
          pbVar11[0x14] = bVar28;
          pbVar11[0x15] = bVar32;
          pbVar11[0x16] = bVar32;
          pbVar11[0x17] = bVar32;
          pbVar11[0x18] = bVar36;
          pbVar11[0x19] = bVar36;
          pbVar11[0x1a] = bVar36;
          pbVar11[0x1b] = bVar38;
          pbVar11[0x1c] = bVar38;
          pbVar11[0x1d] = bVar38;
          pbVar11[0x1e] = bVar40;
          pbVar11[0x1f] = bVar40;
          pbVar11[0x20] = bVar40;
          pbVar11[0x21] = bVar42;
          pbVar11[0x22] = bVar42;
          pbVar11[0x23] = bVar42;
          pbVar11[0x24] = bVar44;
          pbVar11[0x25] = bVar44;
          pbVar11[0x26] = bVar44;
          pbVar11[0x27] = bVar46;
          pbVar11[0x28] = bVar46;
          pbVar11[0x29] = bVar46;
          pbVar11[0x2a] = bVar29;
          pbVar11[0x2b] = bVar29;
          pbVar11[0x2c] = bVar29;
          pbVar11[0x2d] = bVar30;
          pbVar11[0x2e] = bVar30;
          pbVar11[0x2f] = bVar30;
          pbVar11 = (byte *)(pbVar11 + 0x30);
        } while (lVar21 != 0);
      }
      do {
        *pbVar10 = param_1[lVar17];
        pbVar10[1] = param_1[lVar17];
        pbVar11 = (byte *)(param_1 + lVar17);
        lVar17 = lVar17 + 2;
        pbVar10[2] = *pbVar11;
        pbVar10 = (byte *)(pbVar10 + 3);
      } while (lVar17 < (long)(param_2 - 1));
    }
    uVar14 = 3;
    break;
  case 4:
    *param_5 = param_2;
    puVar15 = (ushort *)(malloc(param_2));
    *param_4 = (undefined8)(puVar15);
    if (0 < (long)(param_2 - 1)) {
      uVar16 = (param_2 - 2 >> 1) + 1;
      if ((uVar16 < 9) ||
         (((void *)puVar15 < param_1 + (param_2 - 2 | 1) &&
          (param_1 < (byte *)((long)puVar15 + (param_2 & 0xfffffffffffffffe)))))) {
        lVar17 = 0;
        puVar19 = (ushort *)(puVar15);
      }
      else {
        uVar18 = 8;
        if ((uVar16 & 7) != 0) {
          uVar18 = uVar16 & 7;
        }
        lVar21 = uVar16 - uVar18;
        lVar17 = lVar21 * 2;
        puVar19 = (ushort *)(puVar15 + lVar21);
        pbVar11 = (byte *)(param_1);
        do {
          bVar31 = *pbVar11;
          bVar23 = pbVar11[2];
          bVar24 = pbVar11[4];
          bVar25 = pbVar11[6];
          bVar26 = pbVar11[8];
          bVar27 = pbVar11[10];
          bVar28 = pbVar11[0xc];
          bVar32 = pbVar11[0xe];
          pbVar11 = (byte *)(pbVar11 + 0x10);
          lVar21 = lVar21 + -8;
          iVar34 = (CONCAT12(bVar27,(ushort)bVar26) & 0xffff) << 3;
          iVar60 = (uint)bVar28 << 3;
          sVar59 = (bVar31 & 0xfc) << 3;
          sVar61 = (bVar23 & 0xfc) << 3;
          sVar62 = (bVar24 & 0xfc) << 3;
          sVar63 = (bVar25 & 0xfc) << 3;
          uVar16 = (decltype(uVar16))CONCAT71((int7)(CONCAT44((uint)bVar27 << 3,iVar34) >> 8),(char)iVar34) &
                   0xffffffffffffffe0;
          uVar35 = (decltype(uVar35))CONCAT15((char)(uVar16 >> 0x28),
                            CONCAT14((char)(uVar16 >> 0x20),
                                     (uint)CONCAT11((char)((uint)iVar34 >> 8),(char)uVar16))) &
                   0x7e0ffffffff;
          uVar16 = (decltype(uVar16))CONCAT71((int7)(CONCAT44((uint)bVar32 << 3,iVar60) >> 8),(char)iVar60) &
                   0xffffffffffffffe0;
          uVar49 = (decltype(uVar49))CONCAT15((char)(uVar16 >> 0x28),
                            CONCAT14((char)(uVar16 >> 0x20),
                                     (uint)CONCAT11((char)((uint)iVar60 >> 8),(char)uVar16))) &
                   0x7e0ffffffff;
          *(ulong *)(puVar15 + 4) =
               CONCAT26(CONCAT11((byte)(uVar49 >> 0x28) | bVar32 & 0xf8,
                                 (byte)(uVar49 >> 0x20) | bVar32 >> 3),
                        CONCAT24(CONCAT11((byte)(uVar49 >> 8) | bVar28 & 0xf8,
                                          (byte)uVar49 | bVar28 >> 3),
                                 CONCAT22(CONCAT11((byte)(uVar35 >> 0x28) | bVar27 & 0xf8,
                                                   (byte)(uVar35 >> 0x20) | bVar27 >> 3),
                                          CONCAT11((byte)(uVar35 >> 8) | bVar26 & 0xf8,
                                                   (byte)uVar35 | bVar26 >> 3))));
          *(ulong *)puVar15 =
               CONCAT26(CONCAT11((byte)((ushort)sVar63 >> 8) | bVar25 & 0xf8,
                                 (byte)sVar63 | bVar25 >> 3),
                        CONCAT24(CONCAT11((byte)((ushort)sVar62 >> 8) | bVar24 & 0xf8,
                                          (byte)sVar62 | bVar24 >> 3),
                                 CONCAT22(CONCAT11((byte)((ushort)sVar61 >> 8) | bVar23 & 0xf8,
                                                   (byte)sVar61 | bVar23 >> 3),
                                          CONCAT11((byte)((ushort)sVar59 >> 8) | bVar31 & 0xf8,
                                                   (byte)sVar59 | bVar31 >> 3))));
          puVar15 = (ushort *)(puVar15 + 8);
        } while (lVar21 != 0);
      }
      do {
        pbVar11 = (byte *)(param_1 + lVar17);
        lVar17 = lVar17 + 2;
        bVar31 = *pbVar11 >> 3;
        *puVar19 = (ushort)bVar31 | (ushort)(*pbVar11 >> 2) << 5 | (ushort)bVar31 << 0xb;
        puVar19 = (ushort *)(puVar19 + 1);
      } while (lVar17 < (long)(param_2 - 1));
    }
    uVar14 = 4;
    break;
  case 5:
    uVar16 = param_2;
    if ((long)param_2 < 0) {
      uVar16 = param_2 + 1;
    }
    *param_5 = (long)uVar16 >> 1;
    pbVar11 = (byte *)(malloc((long)uVar16 >> 1));
    *param_4 = (undefined8)(pbVar11);
    if (1 < (long)param_2) {
      uVar16 = (param_2 - 2 >> 1) + 1;
      if (uVar16 < 0x21) {
        uVar16 = 1;
      }
      else if ((pbVar11 < param_1 + (param_2 & 0xfffffffffffffffe)) &&
              (param_1 + 1 < pbVar11 + (param_2 - 2 >> 1) + 1)) {
        uVar16 = 1;
      }
      else {
        uVar18 = 0x20;
        if ((uVar16 & 0x1f) != 0) {
          uVar18 = uVar16 & 0x1f;
        }
        lVar17 = uVar16 - uVar18;
        pbVar10 = (byte *)(pbVar11 + 0x10);
        uVar16 = lVar17 * 2 | 1;
        pbVar11 = (byte *)(pbVar11 + lVar17);
        pbVar9 = (byte *)(param_1 + 0x21);
        do {
          bVar31 = *pbVar9;
          bVar23 = pbVar9[2];
          bVar24 = pbVar9[4];
          bVar25 = pbVar9[6];
          bVar26 = pbVar9[8];
          bVar27 = pbVar9[10];
          bVar28 = pbVar9[0xc];
          bVar32 = pbVar9[0xe];
          bVar36 = pbVar9[0x10];
          bVar38 = pbVar9[0x12];
          bVar40 = pbVar9[0x14];
          bVar42 = pbVar9[0x16];
          bVar44 = pbVar9[0x18];
          bVar46 = pbVar9[0x1a];
          bVar29 = pbVar9[0x1c];
          bVar30 = pbVar9[0x1e];
          bVar33 = pbVar9[-0x20];
          bVar37 = pbVar9[-0x1e];
          bVar39 = pbVar9[-0x1c];
          bVar41 = pbVar9[-0x1a];
          bVar43 = pbVar9[-0x18];
          bVar45 = pbVar9[-0x16];
          bVar47 = pbVar9[-0x14];
          bVar48 = pbVar9[-0x12];
          pbVar8 = (byte *)(pbVar9 + -0x10);
          pbVar7 = (byte *)(pbVar9 + -0xe);
          pbVar6 = (byte *)(pbVar9 + -0xc);
          pbVar5 = (byte *)(pbVar9 + -10);
          pbVar4 = (byte *)(pbVar9 + -8);
          pbVar3 = (byte *)(pbVar9 + -6);
          pbVar13 = (byte *)(pbVar9 + -4);
          pbVar12 = (byte *)(pbVar9 + -2);
          lVar17 = lVar17 + -0x20;
          pbVar9 = (byte *)(pbVar9 + 0x40);
          *(ulong *)(pbVar10 + -8) =
               CONCAT17(*pbVar12,CONCAT16(*pbVar13,CONCAT15(*pbVar3,CONCAT14(*pbVar4,CONCAT13(*
                                                  pbVar5,CONCAT12(*pbVar6,CONCAT11(*pbVar7,*pbVar8))
                                                  )))));
          *(ulong *)(pbVar10 + -0x10) =
               CONCAT17(bVar48,CONCAT16(bVar47,CONCAT15(bVar45,CONCAT14(bVar43,CONCAT13(bVar41,
                                                  CONCAT12(bVar39,CONCAT11(bVar37,bVar33)))))));
          *(ulong *)(pbVar10 + 8) =
               CONCAT17(bVar30,CONCAT16(bVar29,CONCAT15(bVar46,CONCAT14(bVar44,CONCAT13(bVar42,
                                                  CONCAT12(bVar40,CONCAT11(bVar38,bVar36)))))));
          *(ulong *)pbVar10 =
               CONCAT17(bVar32,CONCAT16(bVar28,CONCAT15(bVar27,CONCAT14(bVar26,CONCAT13(bVar25,
                                                  CONCAT12(bVar24,CONCAT11(bVar23,bVar31)))))));
          pbVar10 = (byte *)(pbVar10 + 0x20);
        } while (lVar17 != 0);
      }
      do {
        pbVar10 = (byte *)(param_1 + uVar16);
        uVar16 = uVar16 + 2;
        *pbVar11 = *pbVar10;
        pbVar11 = (byte *)(pbVar11 + 1);
      } while ((long)uVar16 < (long)param_2);
    }
    uVar14 = 5;
    break;
  case 6:
    uVar16 = param_2;
    if ((long)param_2 < 0) {
      uVar16 = param_2 + 1;
    }
    *param_5 = (long)uVar16 >> 1;
    pbVar11 = (byte *)(malloc((long)uVar16 >> 1));
    *param_4 = (undefined8)(pbVar11);
    if (0 < (long)(param_2 - 1)) {
      uVar18 = param_2 - 2;
      uVar16 = (uVar18 >> 1) + 1;
      pbVar10 = (byte *)(pbVar11);
      if (uVar16 < 0x21) {
        lVar17 = 0;
      }
      else if ((pbVar11 < param_1 + (uVar18 | 1)) && (param_1 < pbVar11 + (uVar18 >> 1) + 1)) {
        lVar17 = 0;
      }
      else {
        uVar18 = 0x20;
        if ((uVar16 & 0x1f) != 0) {
          uVar18 = uVar16 & 0x1f;
        }
        lVar21 = uVar16 - uVar18;
        pbVar9 = (byte *)(param_1 + 0x20);
        pbVar10 = (byte *)(pbVar11 + lVar21);
        lVar17 = lVar21 * 2;
        pbVar11 = (byte *)(pbVar11 + 0x10);
        do {
          bVar31 = *pbVar9;
          bVar23 = pbVar9[2];
          bVar24 = pbVar9[4];
          bVar25 = pbVar9[6];
          bVar26 = pbVar9[8];
          bVar27 = pbVar9[10];
          bVar28 = pbVar9[0xc];
          bVar32 = pbVar9[0xe];
          bVar36 = pbVar9[0x10];
          bVar38 = pbVar9[0x12];
          bVar40 = pbVar9[0x14];
          bVar42 = pbVar9[0x16];
          bVar44 = pbVar9[0x18];
          bVar46 = pbVar9[0x1a];
          bVar29 = pbVar9[0x1c];
          bVar30 = pbVar9[0x1e];
          bVar33 = pbVar9[-0x20];
          bVar37 = pbVar9[-0x1e];
          bVar39 = pbVar9[-0x1c];
          bVar41 = pbVar9[-0x1a];
          bVar43 = pbVar9[-0x18];
          bVar45 = pbVar9[-0x16];
          bVar47 = pbVar9[-0x14];
          bVar48 = pbVar9[-0x12];
          pbVar12 = (byte *)(pbVar9 + -0x10);
          pbVar13 = (byte *)(pbVar9 + -0xe);
          pbVar3 = (byte *)(pbVar9 + -0xc);
          pbVar4 = (byte *)(pbVar9 + -10);
          pbVar5 = (byte *)(pbVar9 + -8);
          pbVar6 = (byte *)(pbVar9 + -6);
          pbVar7 = (byte *)(pbVar9 + -4);
          pbVar8 = (byte *)(pbVar9 + -2);
          pbVar9 = (byte *)(pbVar9 + 0x40);
          lVar21 = lVar21 + -0x20;
          *(ulong *)(pbVar11 + -8) =
               CONCAT17(*pbVar8,CONCAT16(*pbVar7,CONCAT15(*pbVar6,CONCAT14(*pbVar5,CONCAT13(*pbVar4,
                                                  CONCAT12(*pbVar3,CONCAT11(*pbVar13,*pbVar12)))))))
          ;
          *(ulong *)(pbVar11 + -0x10) =
               CONCAT17(bVar48,CONCAT16(bVar47,CONCAT15(bVar45,CONCAT14(bVar43,CONCAT13(bVar41,
                                                  CONCAT12(bVar39,CONCAT11(bVar37,bVar33)))))));
          *(ulong *)(pbVar11 + 8) =
               CONCAT17(bVar30,CONCAT16(bVar29,CONCAT15(bVar46,CONCAT14(bVar44,CONCAT13(bVar42,
                                                  CONCAT12(bVar40,CONCAT11(bVar38,bVar36)))))));
          *(ulong *)pbVar11 =
               CONCAT17(bVar32,CONCAT16(bVar28,CONCAT15(bVar27,CONCAT14(bVar26,CONCAT13(bVar25,
                                                  CONCAT12(bVar24,CONCAT11(bVar23,bVar31)))))));
          pbVar11 = (byte *)(pbVar11 + 0x20);
        } while (lVar21 != 0);
      }
      do {
        pbVar11 = (byte *)(param_1 + lVar17);
        lVar17 = lVar17 + 2;
        *pbVar10 = *pbVar11;
        pbVar10 = (byte *)(pbVar10 + 1);
      } while (lVar17 < (long)(param_2 - 1));
    }
    uVar14 = 6;
    break;
  default:
    uVar14 = 7;
    *param_4 = (undefined8)(param_1);
    *param_5 = param_2;
    break;
  case 8:
    *param_5 = param_2;
    puVar15 = (ushort *)(malloc(param_2));
    *param_4 = (undefined8)(puVar15);
    if (0 < (long)(param_2 - 1)) {
      uVar16 = (param_2 - 2 >> 1) + 1;
      if ((uVar16 < 8) ||
         (((void *)puVar15 < param_1 + (param_2 & 0xfffffffffffffffe) &&
          (param_1 < (byte *)((long)puVar15 + (param_2 & 0xfffffffffffffffe)))))) {
        lVar17 = 0;
        puVar19 = (ushort *)(puVar15);
      }
      else {
        uVar20 = uVar16 & 0xfffffffffffffff8;
        lVar17 = uVar20 * 2;
        puVar19 = (ushort *)(puVar15 + uVar20);
        uVar18 = uVar20;
        pbVar11 = (byte *)(param_1);
        do {
          bVar31 = *pbVar11;
          bVar32 = pbVar11[1];
          pbVar9 = (byte *)(pbVar11 + 2);
          bVar36 = pbVar11[3];
          pbVar8 = (byte *)(pbVar11 + 4);
          bVar38 = pbVar11[5];
          pbVar7 = (byte *)(pbVar11 + 6);
          bVar40 = pbVar11[7];
          pbVar6 = (byte *)(pbVar11 + 8);
          bVar42 = pbVar11[9];
          pbVar5 = (byte *)(pbVar11 + 10);
          bVar44 = pbVar11[0xb];
          pbVar4 = (byte *)(pbVar11 + 0xc);
          bVar46 = pbVar11[0xd];
          pbVar3 = (byte *)(pbVar11 + 0xe);
          pbVar10 = (byte *)(pbVar11 + 0xf);
          pbVar11 = (byte *)(pbVar11 + 0x10);
          uVar18 = uVar18 - 8;
          uVar50 = (decltype(uVar50))CONCAT17(*pbVar3,CONCAT16(*pbVar4,CONCAT15(*pbVar5,CONCAT14(*pbVar6,CONCAT13(*
                                                  pbVar7,CONCAT12(*pbVar8,CONCAT11(*pbVar9,bVar31)))
                                                  )))) & 0xf0f0f0f0f0f0f0f0;
          uVar2 = (decltype(uVar2))CONCAT12((char)(uVar50 >> 8),CONCAT11(*pbVar9,bVar31)) & 0xff00f0;
          bVar23 = (byte)(uVar50 >> 0x10);
          bVar24 = (byte)(uVar50 >> 0x18);
          bVar25 = (byte)(uVar50 >> 0x20);
          bVar26 = (byte)(uVar50 >> 0x28);
          bVar27 = (byte)(uVar50 >> 0x30);
          bVar28 = (byte)(uVar50 >> 0x38);
          bVar31 = (byte)(uVar2 >> 0x10);
          *(ulong *)(puVar15 + 4) =
               CONCAT26(CONCAT11((byte)(((uint)bVar28 << 4) >> 8) | bVar28,bVar28 | *pbVar10 >> 4),
                        CONCAT24(CONCAT11((byte)(((uint)bVar27 << 4) >> 8) | bVar27,
                                          bVar27 | bVar46 >> 4),
                                 CONCAT22(CONCAT11((byte)(((uint)bVar26 << 4) >> 8) | bVar26,
                                                   bVar26 | bVar44 >> 4),
                                          CONCAT11((byte)(((CONCAT12(bVar26,(ushort)bVar25) & 0xffff
                                                           ) << 4) >> 8) | bVar25,
                                                   bVar25 | bVar42 >> 4))));
          *(ulong *)puVar15 =
               CONCAT26(CONCAT11((byte)(((uint)bVar24 << 4) >> 8) | bVar24,bVar24 | bVar40 >> 4),
                        CONCAT24(CONCAT11((byte)(((uint)bVar23 << 4) >> 8) | bVar23,
                                          bVar23 | bVar38 >> 4),
                                 CONCAT22(CONCAT11((byte)(((uint)bVar31 << 4) >> 8) | bVar31,
                                                   bVar31 | bVar36 >> 4),
                                          CONCAT11((byte)(((uVar2 & 0xffff) << 4) >> 8) |
                                                   (byte)uVar2,
                                                   (byte)uVar2 |
                                                   (byte)(((ulong)CONCAT16(bVar46,CONCAT15(bVar44,
                                                  CONCAT14(bVar42,CONCAT13(bVar40,CONCAT12(bVar38,
                                                  CONCAT11(bVar36,bVar32)))))) & 0xf0) >> 4)))));
          puVar15 = (ushort *)(puVar15 + 8);
        } while (uVar18 != 0);
        if (uVar16 == uVar20) goto LAB_00883388;
      }
      do {
        pbVar11 = (byte *)(param_1 + lVar17);
        bVar31 = *pbVar11;
        lVar17 = lVar17 + 2;
        bVar23 = bVar31 >> 4;
        *puVar19 = bVar31 & 0xf0 | (ushort)bVar23 << 8 | (ushort)bVar23 << 0xc |
                   (ushort)(pbVar11[1] >> 4);
        puVar19 = (ushort *)(puVar19 + 1);
      } while (lVar17 < (long)(param_2 - 1));
    }
LAB_00883388:
    uVar14 = 8;
    break;
  case 9:
    *param_5 = param_2;
    puVar15 = (ushort *)(malloc(param_2));
    *param_4 = (undefined8)(puVar15);
    if (0 < (long)(param_2 - 1)) {
      uVar16 = (param_2 - 2 >> 1) + 1;
      if ((uVar16 < 8) ||
         (((void *)puVar15 < param_1 + (param_2 & 0xfffffffffffffffe) &&
          (param_1 < (byte *)((long)puVar15 + (param_2 & 0xfffffffffffffffe)))))) {
        lVar17 = 0;
        puVar19 = (ushort *)(puVar15);
      }
      else {
        uVar20 = uVar16 & 0xfffffffffffffff8;
        lVar17 = uVar20 * 2;
        puVar19 = (ushort *)(puVar15 + uVar20);
        uVar18 = uVar20;
        pbVar11 = (byte *)(param_1);
        do {
          bVar31 = *pbVar11;
          bVar32 = pbVar11[1];
          pbVar3 = (byte *)(pbVar11 + 2);
          bVar36 = pbVar11[3];
          pbVar4 = (byte *)(pbVar11 + 4);
          bVar38 = pbVar11[5];
          pbVar5 = (byte *)(pbVar11 + 6);
          bVar40 = pbVar11[7];
          pbVar6 = (byte *)(pbVar11 + 8);
          bVar42 = pbVar11[9];
          pbVar7 = (byte *)(pbVar11 + 10);
          bVar44 = pbVar11[0xb];
          pbVar8 = (byte *)(pbVar11 + 0xc);
          bVar46 = pbVar11[0xd];
          pbVar9 = (byte *)(pbVar11 + 0xe);
          pbVar10 = (byte *)(pbVar11 + 0xf);
          pbVar11 = (byte *)(pbVar11 + 0x10);
          uVar18 = uVar18 - 8;
          uVar50 = (decltype(uVar50))CONCAT17(*pbVar9,CONCAT16(*pbVar8,CONCAT15(*pbVar7,CONCAT14(*pbVar6,CONCAT13(*
                                                  pbVar5,CONCAT12(*pbVar4,CONCAT11(*pbVar3,bVar31)))
                                                  )))) & 0xf8f8f8f8f8f8f8f8;
          uVar2 = (decltype(uVar2))CONCAT12((char)(uVar50 >> 8),CONCAT11(*pbVar3,bVar31)) & 0xff00f8;
          bVar23 = (byte)(uVar50 >> 0x10);
          bVar24 = (byte)(uVar50 >> 0x18);
          bVar25 = (byte)(uVar50 >> 0x20);
          bVar26 = (byte)(uVar50 >> 0x28);
          bVar27 = (byte)(uVar50 >> 0x30);
          bVar28 = (byte)(uVar50 >> 0x38);
          bVar31 = (byte)(uVar2 >> 0x10);
          iVar60 = (uVar2 & 0xffff) << 3;
          iVar34 = (CONCAT12(bVar26,(ushort)bVar25) & 0xffff) << 3;
          *(ulong *)(puVar15 + 4) =
               CONCAT26(CONCAT11(bVar28 | (byte)(((uint)bVar28 << 3) >> 8),
                                 (byte)((uint)bVar28 << 3) | bVar28 >> 2 | *pbVar10 >> 7),
                        CONCAT24(CONCAT11(bVar27 | (byte)(((uint)bVar27 << 3) >> 8),
                                          (byte)((uint)bVar27 << 3) | bVar27 >> 2 | bVar46 >> 7),
                                 CONCAT22(CONCAT11(bVar26 | (byte)(((uint)bVar26 << 3) >> 8),
                                                   (byte)((uint)bVar26 << 3) | bVar26 >> 2 |
                                                   bVar44 >> 7),
                                          CONCAT11(bVar25 | (byte)((uint)iVar34 >> 8),
                                                   (byte)iVar34 | bVar25 >> 2 | bVar42 >> 7))));
          *(ulong *)puVar15 =
               CONCAT26(CONCAT11(bVar24 | (byte)(((uint)bVar24 << 3) >> 8),
                                 (byte)((uint)bVar24 << 3) | bVar24 >> 2 | bVar40 >> 7),
                        CONCAT24(CONCAT11(bVar23 | (byte)(((uint)bVar23 << 3) >> 8),
                                          (byte)((uint)bVar23 << 3) | bVar23 >> 2 | bVar38 >> 7),
                                 CONCAT22(CONCAT11(bVar31 | (byte)(((uint)bVar31 << 3) >> 8),
                                                   (byte)((uint)bVar31 << 3) | bVar31 >> 2 |
                                                   bVar36 >> 7),
                                          CONCAT11((byte)uVar2 | (byte)((uint)iVar60 >> 8),
                                                   (byte)iVar60 | (byte)((uVar2 & 0xffff) >> 2) |
                                                   (byte)(((ulong)CONCAT16(bVar46,CONCAT15(bVar44,
                                                  CONCAT14(bVar42,CONCAT13(bVar40,CONCAT12(bVar38,
                                                  CONCAT11(bVar36,bVar32)))))) & 0x80) >> 7)))));
          puVar15 = (ushort *)(puVar15 + 8);
        } while (uVar18 != 0);
        if (uVar16 == uVar20) goto LAB_00883418;
      }
      do {
        pbVar11 = (byte *)(param_1 + lVar17);
        bVar31 = *pbVar11;
        lVar17 = lVar17 + 2;
        uVar1 = bVar31 & 0xf8;
        *puVar19 = (ushort)(uVar1 << 3) | (ushort)(bVar31 >> 3) << 0xb | (ushort)(uVar1 >> 2) |
                   (ushort)(pbVar11[1] >> 7);
        puVar19 = (ushort *)(puVar19 + 1);
      } while (lVar17 < (long)(param_2 - 1));
    }
LAB_00883418:
    uVar14 = 9;
  }
  return uVar14;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_convertAI88ToFormat(0x783160UL, (void *)static_cast<undefined8 (*)(byte *, ulong, undefined4, undefined8 *, size_t *)>(&cocos2d_Texture2D_convertAI88ToFormat));
