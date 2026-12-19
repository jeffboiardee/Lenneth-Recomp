#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
lift_vreg NEON_umull(...);
// convertRGB888ToFormat @ 0x883854

/* cocos2d_Texture2D_convertRGB888ToFormat(unsigned char const*, long,
   cocos2d::Texture2D::PixelFormat, unsigned char**, long*) */

undefined8
cocos2d_Texture2D_convertRGB888ToFormat(ushort *param_1,size_t param_2,undefined4 param_3,undefined8 *param_4,size_t *param_5)

{
  ulong uVar1;
  lift_vreg auVar2;
  lift_vreg auVar3;
  uint3 uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  ushort uVar14;
  ushort uVar15;
  ushort uVar16;
  ushort uVar17;
  ushort uVar18;
  ushort uVar19;
  ushort uVar20;
  ushort uVar21;
  ushort uVar22;
  ushort uVar23;
  ushort uVar24;
  ushort uVar25;
  ushort uVar26;
  ushort uVar27;
  ushort *puVar36;
  ushort *puVar35;
  ushort *puVar34;
  ushort *puVar33;
  ushort *puVar32;
  ushort *puVar31;
  ushort *puVar30;
  ushort *puVar29;
  ushort *puVar28;
  ushort *puVar47;
  ushort *puVar46;
  ushort *puVar45;
  ushort *puVar44;
  ushort *puVar43;
  ushort *puVar42;
  ushort *puVar41;
  ushort *puVar40;
  ushort *puVar39;
  ushort *puVar38;
  ushort *puVar37;
  undefined1 *puVar51;
  undefined1 *puVar50;
  undefined1 *puVar49;
  undefined1 *puVar48;
  byte *pbVar62;
  undefined1 *puVar61;
  undefined1 *puVar60;
  byte *pbVar59;
  undefined1 *puVar58;
  undefined1 *puVar57;
  undefined1 *puVar56;
  undefined1 *puVar55;
  byte *pbVar54;
  undefined1 *puVar53;
  undefined1 *puVar52;
  undefined1 *puVar72;
  undefined1 *puVar71;
  undefined1 *puVar70;
  byte *pbVar69;
  undefined1 *puVar68;
  undefined1 *puVar67;
  undefined1 *puVar66;
  byte *pbVar65;
  byte *pbVar64;
  byte *pbVar63;
  ushort *puVar73;
  size_t sVar74;
  ulong *puVar75;
  long lVar76;
  ushort *puVar77;
  ulong uVar78;
  ulong *puVar79;
  ulong uVar80;
  ushort *puVar81;
  undefined1 uVar82;
  undefined1 uVar83;
  undefined1 uVar84;
  undefined1 uVar85;
  undefined1 uVar86;
  undefined1 uVar87;
  undefined1 uVar88;
  undefined1 uVar89;
  undefined1 uVar90;
  undefined2 uVar91;
  undefined4 uVar92;
  byte bVar94;
  undefined1 uVar95;
  undefined1 uVar96;
  undefined6 uVar93;
  undefined1 uVar97;
  undefined1 uVar98;
  undefined2 uVar99;
  undefined4 uVar100;
  undefined1 uVar102;
  undefined1 uVar103;
  undefined6 uVar101;
  undefined1 uVar104;
  undefined1 uVar105;
  undefined1 uVar106;
  undefined1 uVar107;
  undefined1 uVar108;
  undefined1 uVar109;
  undefined1 uVar110;
  undefined1 uVar111;
  undefined1 uVar112;
  short sVar113;
  byte bVar115;
  short sVar114;
  short sVar116;
  short sVar117;
  short sVar118;
  short sVar119;
  short sVar120;
  short sVar121;
  ulong uVar122;
  ulong uVar123;
  ulong uVar124;
  lift_vreg auVar125;
  lift_vreg auVar126;
  lift_vreg auVar127;
  ulong uVar128;
  lift_vreg auVar129;
  lift_vreg auVar130;
  byte bVar134;
  lift_vreg auVar131;
  lift_vreg auVar132;
  lift_vreg auVar133;
  lift_vreg auVar135;
  lift_vreg auVar136;
  lift_vreg auVar137;
  lift_vreg auVar138;
  lift_vreg auVar139;
  lift_vreg auVar140;
  lift_vreg auVar141;
  lift_vreg auVar142;
  lift_vreg auVar143;
  lift_vreg auVar144;
  lift_vreg auVar145;
  lift_vreg auVar146;
  lift_vreg auVar147;
  lift_vreg auVar148;
  lift_vreg auVar149;
  lift_vreg auVar150;
  ushort uVar151;
  lift_vreg auVar152;
  lift_vreg auVar153;
  lift_vreg auVar154;
  lift_vreg auVar155;
  lift_vreg auVar156;
  lift_vreg auVar157;
  lift_vreg auVar158;
  
  switch(param_3) {
  case 2:
    break;
  default:
    *param_4 = (undefined8)(param_1);
    *param_5 = param_2;
    return 3;
  case 4:
    sVar74 = ((long)param_2 / 3) * 2;
    *param_5 = sVar74;
    puVar73 = (ushort *)(malloc(sVar74));
    *param_4 = (undefined8)(puVar73);
    if (0 < (long)(param_2 - 2)) {
      uVar78 = (param_2 - 3) / 3;
      uVar1 = uVar78 + 1;
      if ((uVar1 < 8) ||
         (((void *)puVar73 < (ushort *)((long)param_1 + uVar78 * 3 + 3) && (param_1 < puVar73 + uVar78 + 1))
         )) {
        lVar76 = 0;
        puVar77 = (ushort *)(puVar73);
      }
      else {
        uVar80 = uVar1 & 0x7ffffffffffffff8;
        puVar77 = (ushort *)(puVar73 + uVar80);
        lVar76 = uVar80 * 3;
        uVar78 = uVar80;
        puVar81 = (ushort *)(param_1);
        do {
          uVar151 = *puVar81;
          puVar57 = (undefined1 *)((long)puVar81 + 1);
          uVar27 = puVar81[1];
          puVar56 = (undefined1 *)((long)puVar81 + 3);
          puVar28 = (ushort *)(puVar81 + 2);
          bVar94 = *(byte *)((long)puVar81 + 5);
          puVar29 = (ushort *)(puVar81 + 3);
          puVar55 = (undefined1 *)((long)puVar81 + 7);
          uVar26 = puVar81[4];
          puVar53 = (undefined1 *)((long)puVar81 + 9);
          puVar30 = (ushort *)(puVar81 + 5);
          bVar115 = *(byte *)((long)puVar81 + 0xb);
          puVar31 = (ushort *)(puVar81 + 6);
          puVar52 = (undefined1 *)((long)puVar81 + 0xd);
          puVar32 = (ushort *)(puVar81 + 7);
          puVar58 = (undefined1 *)((long)puVar81 + 0xf);
          puVar33 = (ushort *)(puVar81 + 8);
          pbVar59 = (byte *)((long)puVar81 + 0x11);
          puVar34 = (ushort *)(puVar81 + 9);
          puVar60 = (undefined1 *)((long)puVar81 + 0x13);
          puVar35 = (ushort *)(puVar81 + 10);
          puVar61 = (undefined1 *)((long)puVar81 + 0x15);
          puVar36 = (ushort *)(puVar81 + 0xb);
          pbVar62 = (byte *)((long)puVar81 + 0x17);
          puVar81 = (ushort *)(puVar81 + 0xc);
          uVar78 = uVar78 - 8;
          uVar122 = (decltype(uVar122))CONCAT17(*puVar61,CONCAT16((char)*puVar34,
                                               CONCAT15(*puVar58,CONCAT14((char)*puVar31,
                                                                          CONCAT13(*puVar53,CONCAT12
                                                  ((char)*puVar29,CONCAT11(*puVar56,(char)uVar151)))
                                                  )))) & 0xf8f8f8f8f8f8f8f8;
          uVar124 = (decltype(uVar124))CONCAT17((char)*puVar36,
                             CONCAT16(*puVar60,CONCAT15((char)*puVar33,
                                                        CONCAT14(*puVar52,CONCAT13((char)*puVar30,
                                                                                   CONCAT12(*puVar55
                                                  ,CONCAT11((char)*puVar28,*puVar57))))))) &
                    0xfcfcfcfcfcfcfcfc;
          sVar113 = (ushort)(byte)uVar124 << 3;
          sVar114 = (ushort)(byte)(uVar124 >> 8) << 3;
          sVar116 = (ushort)(byte)(uVar124 >> 0x10) << 3;
          sVar117 = (ushort)(byte)(uVar124 >> 0x18) << 3;
          sVar118 = (ushort)(byte)(uVar124 >> 0x20) << 3;
          sVar119 = (ushort)(byte)(uVar124 >> 0x28) << 3;
          sVar120 = (ushort)(byte)(uVar124 >> 0x30) << 3;
          sVar121 = (ushort)(byte)(uVar124 >> 0x38) << 3;
          *(ulong *)(puVar73 + 4) =
               CONCAT17((byte)((ushort)sVar121 >> 8) | (byte)(uVar122 >> 0x38),
                        CONCAT16((byte)sVar121 | *pbVar62 >> 3,
                                 CONCAT15((byte)((ushort)sVar120 >> 8) | (byte)(uVar122 >> 0x30),
                                          CONCAT14((byte)sVar120 | *(unsigned char *)puVar35 >> 3,
                                                   CONCAT13((byte)((ushort)sVar119 >> 8) |
                                                            (byte)(uVar122 >> 0x28),
                                                            CONCAT12((byte)sVar119 | *pbVar59 >> 3,
                                                                     CONCAT11((byte)((ushort)sVar118
                                                                                    >> 8) |
                                                                              (byte)(uVar122 >> 0x20
                                                                                    ),(byte)sVar118
                                                                                      | (byte)*
                                                  puVar32 >> 3)))))));
          *(ulong *)puVar73 =
               CONCAT17((byte)((ushort)sVar117 >> 8) | (byte)(uVar122 >> 0x18),
                        CONCAT16((byte)sVar117 | bVar115 >> 3,
                                 CONCAT15((byte)((ushort)sVar116 >> 8) | (byte)(uVar122 >> 0x10),
                                          CONCAT14((byte)sVar116 | (byte)uVar26 >> 3,
                                                   CONCAT13((byte)((ushort)sVar114 >> 8) |
                                                            (byte)(uVar122 >> 8),
                                                            CONCAT12((byte)sVar114 | bVar94 >> 3,
                                                                     CONCAT11((byte)((ushort)sVar113
                                                                                    >> 8) |
                                                                              (byte)uVar122,
                                                                              (byte)sVar113 |
                                                                              (byte)uVar27 >> 3)))))
                                ));
          puVar73 = (ushort *)(puVar73 + 8);
        } while (uVar78 != 0);
        if (uVar1 == uVar80) {
          return 4;
        }
      }
      do {
        pbVar62 = (byte *)((long)param_1 + lVar76);
        lVar76 = lVar76 + 3;
        *puVar77 = (*pbVar62 & 0xf8) << 8 | (ushort)(pbVar62[1] >> 2) << 5 |
                   (ushort)(pbVar62[2] >> 3);
        puVar77 = (ushort *)(puVar77 + 1);
      } while (lVar76 < (long)(param_2 - 2));
    }
    return 4;
  case 5:
    *param_5 = (long)param_2 / 3;
    puVar61 = (undefined1 *)(malloc((long)param_2 / 3));
    *param_4 = (undefined8)(puVar61);
    if (0 < (long)(param_2 - 2)) {
      uVar78 = (param_2 - 3) / 3;
      uVar1 = uVar78 + 1;
      if ((uVar1 < 0x10) ||
         (((void *)puVar61 < (undefined1 *)((long)param_1 + uVar78 * 3 + 3) &&
          (param_1 < puVar61 + uVar78 + 1)))) {
        lVar76 = 0;
        puVar52 = (undefined1 *)(puVar61);
      }
      else {
        uVar80 = uVar1 & 0x7ffffffffffffff0;
        puVar52 = (undefined1 *)(puVar61 + uVar80);
        lVar76 = uVar80 * 3;
        uVar78 = uVar80;
        puVar73 = (ushort *)(param_1);
        do {
          uVar151 = *puVar73;
          pbVar64 = (byte *)((long)puVar73 + 1);
          puVar37 = (ushort *)(puVar73 + 1);
          puVar70 = (undefined1 *)((long)puVar73 + 3);
          puVar38 = (ushort *)(puVar73 + 2);
          pbVar65 = (byte *)((long)puVar73 + 5);
          puVar39 = (ushort *)(puVar73 + 3);
          pbVar69 = (byte *)((long)puVar73 + 7);
          puVar40 = (ushort *)(puVar73 + 4);
          puVar68 = (undefined1 *)((long)puVar73 + 9);
          puVar41 = (ushort *)(puVar73 + 5);
          pbVar54 = (byte *)((long)puVar73 + 0xb);
          puVar42 = (ushort *)(puVar73 + 6);
          puVar67 = (undefined1 *)((long)puVar73 + 0xd);
          puVar43 = (ushort *)(puVar73 + 7);
          puVar66 = (undefined1 *)((long)puVar73 + 0xf);
          puVar44 = (ushort *)(puVar73 + 8);
          puVar51 = (undefined1 *)((long)puVar73 + 0x11);
          puVar45 = (ushort *)(puVar73 + 9);
          puVar50 = (undefined1 *)((long)puVar73 + 0x13);
          puVar46 = (ushort *)(puVar73 + 10);
          puVar49 = (undefined1 *)((long)puVar73 + 0x15);
          puVar36 = (ushort *)(puVar73 + 0xb);
          puVar48 = (undefined1 *)((long)puVar73 + 0x17);
          puVar28 = (ushort *)(puVar73 + 0xc);
          pbVar59 = (byte *)((long)puVar73 + 0x19);
          puVar29 = (ushort *)(puVar73 + 0xd);
          puVar53 = (undefined1 *)((long)puVar73 + 0x1b);
          puVar30 = (ushort *)(puVar73 + 0xe);
          bVar94 = *(byte *)((long)puVar73 + 0x1d);
          puVar77 = (ushort *)(puVar73 + 0xf);
          pbVar62 = (byte *)((long)puVar73 + 0x1f);
          bVar115 = (byte)puVar73[0x10];
          puVar58 = (undefined1 *)((long)puVar73 + 0x21);
          puVar32 = (ushort *)(puVar73 + 0x11);
          bVar134 = *(byte *)((long)puVar73 + 0x23);
          puVar33 = (ushort *)(puVar73 + 0x12);
          puVar57 = (undefined1 *)((long)puVar73 + 0x25);
          puVar34 = (ushort *)(puVar73 + 0x13);
          puVar56 = (undefined1 *)((long)puVar73 + 0x27);
          puVar35 = (ushort *)(puVar73 + 0x14);
          puVar71 = (undefined1 *)((long)puVar73 + 0x29);
          puVar47 = (ushort *)(puVar73 + 0x15);
          puVar60 = (undefined1 *)((long)puVar73 + 0x2b);
          puVar31 = (ushort *)(puVar73 + 0x16);
          puVar55 = (undefined1 *)((long)puVar73 + 0x2d);
          puVar81 = (ushort *)(puVar73 + 0x17);
          puVar72 = (undefined1 *)((long)puVar73 + 0x2f);
          puVar73 = (ushort *)(puVar73 + 0x18);
          uVar78 = uVar78 - 0x10;
          LIFT_LANE(auVar135, 0, 8) =
               CONCAT17(0,CONCAT16(*puVar58,(uint6)CONCAT14((char)*puVar77,
                                                            (uint)CONCAT12(*puVar53,(ushort)(byte)*
                                                  puVar28))));
          LIFT_LANE(auVar135, 8, 1) = (char)*puVar33;
          LIFT_LANE(auVar135, 9, 1) = 0;
          LIFT_LANE(auVar135, 10, 1) = *puVar56;
          LIFT_LANE(auVar135, 0xb, 1) = 0;
          LIFT_LANE(auVar135, 0xc, 1) = (char)*puVar47;
          LIFT_LANE(auVar135, 0xd, 1) = 0;
          LIFT_LANE(auVar135, 0xe, 1) = *puVar55;
          LIFT_LANE(auVar135, 0xf, 1) = 0;
          LIFT_LANE(auVar139, 0, 8) =
               CONCAT17(0,CONCAT16(*puVar68,(uint6)CONCAT14((char)*puVar39,
                                                            (uint)CONCAT12(*puVar70,(ushort)(byte)
                                                  uVar151))));
          LIFT_LANE(auVar139, 8, 1) = (char)*puVar42;
          LIFT_LANE(auVar139, 9, 1) = 0;
          LIFT_LANE(auVar139, 10, 1) = *puVar66;
          LIFT_LANE(auVar139, 0xb, 1) = 0;
          LIFT_LANE(auVar139, 0xc, 1) = (char)*puVar45;
          LIFT_LANE(auVar139, 0xd, 1) = 0;
          LIFT_LANE(auVar139, 0xe, 1) = *puVar49;
          LIFT_LANE(auVar139, 0xf, 1) = 0;
          LIFT_LANE(auVar143, 0, 4) = CONCAT13(0,CONCAT12(*(unsigned char *)puVar38,(ushort)*pbVar64));
          LIFT_LANE(auVar143, 4, 1) = *pbVar69;
          LIFT_LANE(auVar143, 5, 1) = 0;
          LIFT_LANE(auVar143, 6, 1) = *(unsigned char *)puVar41;
          LIFT_LANE(auVar143, 7, 1) = 0;
          LIFT_LANE(auVar143, 8, 1) = *puVar67;
          LIFT_LANE(auVar143, 9, 1) = 0;
          LIFT_LANE(auVar143, 10, 1) = (char)*puVar44;
          LIFT_LANE(auVar143, 0xb, 1) = 0;
          LIFT_LANE(auVar143, 0xc, 1) = *puVar50;
          LIFT_LANE(auVar143, 0xd, 1) = 0;
          LIFT_LANE(auVar143, 0xe, 1) = (char)*puVar36;
          LIFT_LANE(auVar143, 0xf, 1) = 0;
          LIFT_LANE(auVar148, 0, 4) = CONCAT13(0,CONCAT12(*(unsigned char *)puVar30,(ushort)*pbVar59));
          LIFT_LANE(auVar148, 4, 1) = *pbVar62;
          LIFT_LANE(auVar148, 5, 1) = 0;
          LIFT_LANE(auVar148, 6, 1) = *(unsigned char *)puVar32;
          LIFT_LANE(auVar148, 7, 1) = 0;
          LIFT_LANE(auVar148, 8, 1) = *puVar57;
          LIFT_LANE(auVar148, 9, 1) = 0;
          LIFT_LANE(auVar148, 10, 1) = (char)*puVar35;
          LIFT_LANE(auVar148, 0xb, 1) = 0;
          LIFT_LANE(auVar148, 0xc, 1) = *puVar60;
          LIFT_LANE(auVar148, 0xd, 1) = 0;
          LIFT_LANE(auVar148, 0xe, 1) = (char)*puVar81;
          LIFT_LANE(auVar148, 0xf, 1) = 0;
          uVar151 = (decltype(uVar151))CONCAT11(0,*(unsigned char *)puVar29);
          LIFT_LANE(auVar125, 0, 4) = CONCAT13(0,CONCAT12(*pbVar65,(ushort)*(unsigned char *)puVar37));
          LIFT_LANE(auVar125, 4, 1) = *(unsigned char *)puVar40;
          LIFT_LANE(auVar125, 5, 1) = 0;
          LIFT_LANE(auVar125, 6, 1) = *pbVar54;
          LIFT_LANE(auVar125, 7, 1) = 0;
          LIFT_LANE(auVar125, 8, 1) = (char)*puVar43;
          LIFT_LANE(auVar125, 9, 1) = 0;
          LIFT_LANE(auVar125, 10, 1) = *puVar51;
          LIFT_LANE(auVar125, 0xb, 1) = 0;
          LIFT_LANE(auVar125, 0xc, 1) = (char)*puVar46;
          LIFT_LANE(auVar125, 0xd, 1) = 0;
          LIFT_LANE(auVar125, 0xe, 1) = *puVar48;
          LIFT_LANE(auVar125, 0xf, 1) = 0;
          auVar142 = NEON_ext(auVar135,auVar135,8,1);
          auVar146 = NEON_ext(auVar139,auVar139,8,1);
          auVar141 = NEON_umull(LIFT_LANE(auVar139, 0, 8),0x12b012b012b012b,2);
          auVar133 = NEON_umull(LIFT_LANE(auVar135, 0, 8),0x12b012b012b012b,2);
          auVar147 = NEON_ext(auVar143,auVar143,8,1);
          auVar146 = NEON_umull(LIFT_LANE(auVar146, 0, 8),0x12b012b012b012b,2);
          auVar145 = NEON_ext(auVar148,auVar148,8,1);
          auVar155 = NEON_ext(auVar125,auVar125,8,1);
          auVar142 = NEON_umull(LIFT_LANE(auVar142, 0, 8),0x12b012b012b012b,2);
          LIFT_LANE(auVar2, 2, 1) = bVar94;
          LIFT_LANE(auVar2, 0, 2) = uVar151;
          LIFT_LANE(auVar2, 3, 1) = 0;
          LIFT_LANE(auVar2, 4, 1) = bVar115;
          LIFT_LANE(auVar2, 5, 1) = 0;
          LIFT_LANE(auVar2, 6, 1) = bVar134;
          LIFT_LANE(auVar2, 7, 1) = 0;
          LIFT_LANE(auVar2, 8, 1) = (char)*puVar34;
          LIFT_LANE(auVar2, 9, 1) = 0;
          LIFT_LANE(auVar2, 10, 1) = *puVar71;
          LIFT_LANE(auVar2, 0xb, 1) = 0;
          LIFT_LANE(auVar2, 0xc, 1) = (char)*puVar31;
          LIFT_LANE(auVar2, 0xd, 1) = 0;
          LIFT_LANE(auVar2, 0xe, 1) = *puVar72;
          LIFT_LANE(auVar2, 0xf, 1) = 0;
          LIFT_LANE(auVar3, 2, 1) = bVar94;
          LIFT_LANE(auVar3, 0, 2) = uVar151;
          LIFT_LANE(auVar3, 3, 1) = 0;
          LIFT_LANE(auVar3, 4, 1) = bVar115;
          LIFT_LANE(auVar3, 5, 1) = 0;
          LIFT_LANE(auVar3, 6, 1) = bVar134;
          LIFT_LANE(auVar3, 7, 1) = 0;
          LIFT_LANE(auVar3, 8, 1) = (char)*puVar34;
          LIFT_LANE(auVar3, 9, 1) = 0;
          LIFT_LANE(auVar3, 10, 1) = *puVar71;
          LIFT_LANE(auVar3, 0xb, 1) = 0;
          LIFT_LANE(auVar3, 0xc, 1) = (char)*puVar31;
          LIFT_LANE(auVar3, 0xd, 1) = 0;
          LIFT_LANE(auVar3, 0xe, 1) = *puVar72;
          LIFT_LANE(auVar3, 0xf, 1) = 0;
          auVar150 = NEON_ext(auVar2,auVar3,8,1);
          LIFT_LANE(auVar126, 0, 8) =
               CONCAT44(LIFT_LANE(auVar133, 4, 4) + (uint)*(unsigned char *)puVar30 * 0x24b + (uint)bVar94 * 0x72 + 500,
                        LIFT_LANE(auVar133, 0, 4) + (LIFT_LANE(auVar148, 0, 4) & 0xffff) * 0x24b + (uint)uVar151 * 0x72 +
                        500);
          LIFT_LANE(auVar126, 8, 4) = LIFT_LANE(auVar133, 8, 4) + (uint)*pbVar62 * 0x24b + (uint)bVar115 * 0x72 + 500;
          LIFT_LANE(auVar126, 12, 4) =
               LIFT_LANE(auVar133, 12, 4) + (uint)*(unsigned char *)puVar32 * 0x24b + (uint)bVar134 * 0x72 + 500;
          LIFT_LANE(auVar136, 0, 8) =
               CONCAT44(LIFT_LANE(auVar141, 4, 4) + (uint)*(unsigned char *)puVar38 * 0x24b + (uint)*pbVar65 * 0x72 + 500,
                        LIFT_LANE(auVar141, 0, 4) + (LIFT_LANE(auVar143, 0, 4) & 0xffff) * 0x24b +
                        (LIFT_LANE(auVar125, 0, 4) & 0xffff) * 0x72 + 500);
          LIFT_LANE(auVar136, 8, 4) =
               LIFT_LANE(auVar141, 8, 4) + (uint)*pbVar69 * 0x24b + (uint)*(unsigned char *)puVar40 * 0x72 + 500;
          LIFT_LANE(auVar136, 12, 4) =
               LIFT_LANE(auVar141, 12, 4) + (uint)*(unsigned char *)puVar41 * 0x24b + (uint)*pbVar54 * 0x72 + 500;
          LIFT_LANE(auVar131, 0, 8) =
               CONCAT44(LIFT_LANE(auVar146, 4, 4) + (uint)(ulong)LIFT_LANE(auVar147, 2, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar155, 2, 2) * 0x72
                        + 500,LIFT_LANE(auVar146, 0, 4) + (uint)(ulong)LIFT_LANE(auVar147, 0, 2) * 0x24b +
                              (uint)(ulong)LIFT_LANE(auVar155, 0, 2) * 0x72 + 500);
          LIFT_LANE(auVar131, 8, 4) =
               LIFT_LANE(auVar146, 8, 4) + (uint)(ulong)LIFT_LANE(auVar147, 4, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar155, 4, 2) * 0x72 + 500;
          LIFT_LANE(auVar131, 12, 4) =
               LIFT_LANE(auVar146, 12, 4) + (uint)(ulong)LIFT_LANE(auVar147, 6, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar155, 6, 2) * 0x72 + 500;
          auVar141 = NEON_umull(LIFT_LANE(auVar136, 0, 8),0x10624dd310624dd3,4);
          LIFT_LANE(auVar129, 0, 8) =
               CONCAT44(LIFT_LANE(auVar142, 4, 4) + (uint)(ulong)LIFT_LANE(auVar145, 2, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar150, 2, 2) * 0x72
                        + 500,LIFT_LANE(auVar142, 0, 4) + (uint)(ulong)LIFT_LANE(auVar145, 0, 2) * 0x24b +
                              (uint)(ulong)LIFT_LANE(auVar150, 0, 2) * 0x72 + 500);
          LIFT_LANE(auVar129, 8, 4) =
               LIFT_LANE(auVar142, 8, 4) + (uint)(ulong)LIFT_LANE(auVar145, 4, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar150, 4, 2) * 0x72 + 500;
          LIFT_LANE(auVar129, 12, 4) =
               LIFT_LANE(auVar142, 12, 4) + (uint)(ulong)LIFT_LANE(auVar145, 6, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar150, 6, 2) * 0x72 + 500;
          auVar142 = NEON_umull(LIFT_LANE(auVar126, 0, 8),0x10624dd310624dd3,4);
          auVar133 = NEON_umull(LIFT_LANE(auVar131, 0, 8),0x10624dd310624dd3,4);
          auVar146 = NEON_umull(LIFT_LANE(auVar129, 0, 8),0x10624dd310624dd3,4);
          puVar61[8] = (char)(LIFT_LANE(auVar142, 4, 4) >> 6);
          puVar61[9] = (char)(LIFT_LANE(auVar142, 12, 4) >> 6);
          puVar61[10] = (char)((LIFT_LANE(auVar126, 8, 8) & 0xffffffff) / 1000);
          puVar61[0xb] = (char)(LIFT_LANE(auVar126, 12, 4) / 1000);
          puVar61[0xc] = (char)(LIFT_LANE(auVar146, 4, 4) >> 6);
          puVar61[0xd] = (char)(LIFT_LANE(auVar146, 12, 4) >> 6);
          puVar61[0xe] = (char)((LIFT_LANE(auVar129, 8, 8) & 0xffffffff) / 1000);
          puVar61[0xf] = (char)(LIFT_LANE(auVar129, 8, 8) / 0x3e800000000);
          *puVar61 = (char)(LIFT_LANE(auVar141, 4, 4) >> 6);
          puVar61[1] = (char)(LIFT_LANE(auVar141, 12, 4) >> 6);
          puVar61[2] = (char)((LIFT_LANE(auVar136, 8, 8) & 0xffffffff) / 1000);
          puVar61[3] = (char)(LIFT_LANE(auVar136, 12, 4) / 1000);
          puVar61[4] = (char)(LIFT_LANE(auVar133, 4, 4) >> 6);
          puVar61[5] = (char)(LIFT_LANE(auVar133, 12, 4) >> 6);
          puVar61[6] = (char)((LIFT_LANE(auVar131, 8, 8) & 0xffffffff) / 1000);
          puVar61[7] = (char)(LIFT_LANE(auVar131, 8, 8) / 0x3e800000000);
          puVar61 = (undefined1 *)(puVar61 + 0x10);
        } while (uVar78 != 0);
        if (uVar1 == uVar80) {
          return 5;
        }
      }
      do {
        pbVar62 = (byte *)((long)param_1 + lVar76);
        lVar76 = lVar76 + 3;
        *puVar52 = (char)((ulong)((uint)pbVar62[1] * 0x24b + (uint)*pbVar62 * 299 +
                                  (uint)pbVar62[2] * 0x72 + 500) / 1000);
        puVar52 = (undefined1 *)(puVar52 + 1);
      } while (lVar76 < (long)(param_2 - 2));
    }
    return 5;
  case 6:
    *param_5 = (long)param_2 / 3;
    puVar61 = (undefined1 *)(malloc((long)param_2 / 3));
    *param_4 = (undefined8)(puVar61);
    if (0 < (long)(param_2 - 2)) {
      uVar78 = (param_2 - 3) / 3;
      uVar1 = uVar78 + 1;
      if ((uVar1 < 0x10) ||
         (((void *)puVar61 < (undefined1 *)((long)param_1 + uVar78 * 3 + 3) &&
          (param_1 < puVar61 + uVar78 + 1)))) {
        lVar76 = 0;
        puVar52 = (undefined1 *)(puVar61);
      }
      else {
        uVar80 = uVar1 & 0x7ffffffffffffff0;
        puVar52 = (undefined1 *)(puVar61 + uVar80);
        lVar76 = uVar80 * 3;
        uVar78 = uVar80;
        puVar73 = (ushort *)(param_1);
        do {
          uVar151 = *puVar73;
          pbVar59 = (byte *)((long)puVar73 + 1);
          puVar47 = (ushort *)(puVar73 + 1);
          puVar72 = (undefined1 *)((long)puVar73 + 3);
          puVar37 = (ushort *)(puVar73 + 2);
          pbVar62 = (byte *)((long)puVar73 + 5);
          puVar38 = (ushort *)(puVar73 + 3);
          pbVar54 = (byte *)((long)puVar73 + 7);
          puVar39 = (ushort *)(puVar73 + 4);
          puVar71 = (undefined1 *)((long)puVar73 + 9);
          puVar40 = (ushort *)(puVar73 + 5);
          pbVar69 = (byte *)((long)puVar73 + 0xb);
          puVar41 = (ushort *)(puVar73 + 6);
          puVar70 = (undefined1 *)((long)puVar73 + 0xd);
          puVar42 = (ushort *)(puVar73 + 7);
          puVar68 = (undefined1 *)((long)puVar73 + 0xf);
          puVar32 = (ushort *)(puVar73 + 8);
          puVar67 = (undefined1 *)((long)puVar73 + 0x11);
          puVar81 = (ushort *)(puVar73 + 9);
          puVar66 = (undefined1 *)((long)puVar73 + 0x13);
          puVar35 = (ushort *)(puVar73 + 10);
          puVar51 = (undefined1 *)((long)puVar73 + 0x15);
          puVar34 = (ushort *)(puVar73 + 0xb);
          puVar50 = (undefined1 *)((long)puVar73 + 0x17);
          puVar33 = (ushort *)(puVar73 + 0xc);
          pbVar65 = (byte *)((long)puVar73 + 0x19);
          puVar77 = (ushort *)(puVar73 + 0xd);
          puVar56 = (undefined1 *)((long)puVar73 + 0x1b);
          puVar31 = (ushort *)(puVar73 + 0xe);
          bVar94 = *(byte *)((long)puVar73 + 0x1d);
          puVar30 = (ushort *)(puVar73 + 0xf);
          pbVar64 = (byte *)((long)puVar73 + 0x1f);
          bVar115 = (byte)puVar73[0x10];
          puVar55 = (undefined1 *)((long)puVar73 + 0x21);
          puVar29 = (ushort *)(puVar73 + 0x11);
          bVar134 = *(byte *)((long)puVar73 + 0x23);
          puVar28 = (ushort *)(puVar73 + 0x12);
          puVar53 = (undefined1 *)((long)puVar73 + 0x25);
          puVar36 = (ushort *)(puVar73 + 0x13);
          puVar57 = (undefined1 *)((long)puVar73 + 0x27);
          puVar46 = (ushort *)(puVar73 + 0x14);
          puVar58 = (undefined1 *)((long)puVar73 + 0x29);
          puVar45 = (ushort *)(puVar73 + 0x15);
          puVar60 = (undefined1 *)((long)puVar73 + 0x2b);
          puVar44 = (ushort *)(puVar73 + 0x16);
          puVar48 = (undefined1 *)((long)puVar73 + 0x2d);
          puVar43 = (ushort *)(puVar73 + 0x17);
          puVar49 = (undefined1 *)((long)puVar73 + 0x2f);
          puVar73 = (ushort *)(puVar73 + 0x18);
          uVar78 = uVar78 - 0x10;
          LIFT_LANE(auVar137, 0, 8) =
               CONCAT17(0,CONCAT16(*puVar55,(uint6)CONCAT14((char)*puVar30,
                                                            (uint)CONCAT12(*puVar56,(ushort)(byte)*
                                                  puVar33))));
          LIFT_LANE(auVar137, 8, 1) = (char)*puVar28;
          LIFT_LANE(auVar137, 9, 1) = 0;
          LIFT_LANE(auVar137, 10, 1) = *puVar57;
          LIFT_LANE(auVar137, 0xb, 1) = 0;
          LIFT_LANE(auVar137, 0xc, 1) = (char)*puVar45;
          LIFT_LANE(auVar137, 0xd, 1) = 0;
          LIFT_LANE(auVar137, 0xe, 1) = *puVar48;
          LIFT_LANE(auVar137, 0xf, 1) = 0;
          LIFT_LANE(auVar140, 0, 8) =
               CONCAT17(0,CONCAT16(*puVar71,(uint6)CONCAT14((char)*puVar38,
                                                            (uint)CONCAT12(*puVar72,(ushort)(byte)
                                                  uVar151))));
          LIFT_LANE(auVar140, 8, 1) = (char)*puVar41;
          LIFT_LANE(auVar140, 9, 1) = 0;
          LIFT_LANE(auVar140, 10, 1) = *puVar68;
          LIFT_LANE(auVar140, 0xb, 1) = 0;
          LIFT_LANE(auVar140, 0xc, 1) = (char)*puVar81;
          LIFT_LANE(auVar140, 0xd, 1) = 0;
          LIFT_LANE(auVar140, 0xe, 1) = *puVar51;
          LIFT_LANE(auVar140, 0xf, 1) = 0;
          LIFT_LANE(auVar144, 0, 4) = CONCAT13(0,CONCAT12(*(unsigned char *)puVar37,(ushort)*pbVar59));
          LIFT_LANE(auVar144, 4, 1) = *pbVar54;
          LIFT_LANE(auVar144, 5, 1) = 0;
          LIFT_LANE(auVar144, 6, 1) = *(unsigned char *)puVar40;
          LIFT_LANE(auVar144, 7, 1) = 0;
          LIFT_LANE(auVar144, 8, 1) = *puVar70;
          LIFT_LANE(auVar144, 9, 1) = 0;
          LIFT_LANE(auVar144, 10, 1) = (char)*puVar32;
          LIFT_LANE(auVar144, 0xb, 1) = 0;
          LIFT_LANE(auVar144, 0xc, 1) = *puVar66;
          LIFT_LANE(auVar144, 0xd, 1) = 0;
          LIFT_LANE(auVar144, 0xe, 1) = (char)*puVar34;
          LIFT_LANE(auVar144, 0xf, 1) = 0;
          LIFT_LANE(auVar149, 0, 4) = CONCAT13(0,CONCAT12(*(unsigned char *)puVar31,(ushort)*pbVar65));
          LIFT_LANE(auVar149, 4, 1) = *pbVar64;
          LIFT_LANE(auVar149, 5, 1) = 0;
          LIFT_LANE(auVar149, 6, 1) = *(unsigned char *)puVar29;
          LIFT_LANE(auVar149, 7, 1) = 0;
          LIFT_LANE(auVar149, 8, 1) = *puVar53;
          LIFT_LANE(auVar149, 9, 1) = 0;
          LIFT_LANE(auVar149, 10, 1) = (char)*puVar46;
          LIFT_LANE(auVar149, 0xb, 1) = 0;
          LIFT_LANE(auVar149, 0xc, 1) = *puVar60;
          LIFT_LANE(auVar149, 0xd, 1) = 0;
          LIFT_LANE(auVar149, 0xe, 1) = (char)*puVar43;
          LIFT_LANE(auVar149, 0xf, 1) = 0;
          uVar151 = (decltype(uVar151))CONCAT11(0,*(unsigned char *)puVar77);
          LIFT_LANE(auVar158, 0, 4) = CONCAT13(0,CONCAT12(*pbVar62,(ushort)*(unsigned char *)puVar47));
          LIFT_LANE(auVar158, 4, 1) = *(unsigned char *)puVar39;
          LIFT_LANE(auVar158, 5, 1) = 0;
          LIFT_LANE(auVar158, 6, 1) = *pbVar69;
          LIFT_LANE(auVar158, 7, 1) = 0;
          LIFT_LANE(auVar158, 8, 1) = (char)*puVar42;
          LIFT_LANE(auVar158, 9, 1) = 0;
          LIFT_LANE(auVar158, 10, 1) = *puVar67;
          LIFT_LANE(auVar158, 0xb, 1) = 0;
          LIFT_LANE(auVar158, 0xc, 1) = (char)*puVar35;
          LIFT_LANE(auVar158, 0xd, 1) = 0;
          LIFT_LANE(auVar158, 0xe, 1) = *puVar50;
          LIFT_LANE(auVar158, 0xf, 1) = 0;
          auVar142 = NEON_ext(auVar137,auVar137,8,1);
          auVar146 = NEON_ext(auVar140,auVar140,8,1);
          auVar141 = NEON_umull(LIFT_LANE(auVar140, 0, 8),0x12b012b012b012b,2);
          auVar133 = NEON_umull(LIFT_LANE(auVar137, 0, 8),0x12b012b012b012b,2);
          auVar147 = NEON_ext(auVar144,auVar144,8,1);
          auVar146 = NEON_umull(LIFT_LANE(auVar146, 0, 8),0x12b012b012b012b,2);
          auVar145 = NEON_ext(auVar149,auVar149,8,1);
          auVar155 = NEON_ext(auVar158,auVar158,8,1);
          auVar142 = NEON_umull(LIFT_LANE(auVar142, 0, 8),0x12b012b012b012b,2);
          LIFT_LANE(auVar156, 2, 1) = bVar94;
          LIFT_LANE(auVar156, 0, 2) = uVar151;
          LIFT_LANE(auVar156, 3, 1) = 0;
          LIFT_LANE(auVar156, 4, 1) = bVar115;
          LIFT_LANE(auVar156, 5, 1) = 0;
          LIFT_LANE(auVar156, 6, 1) = bVar134;
          LIFT_LANE(auVar156, 7, 1) = 0;
          LIFT_LANE(auVar156, 8, 1) = (char)*puVar36;
          LIFT_LANE(auVar156, 9, 1) = 0;
          LIFT_LANE(auVar156, 10, 1) = *puVar58;
          LIFT_LANE(auVar156, 0xb, 1) = 0;
          LIFT_LANE(auVar156, 0xc, 1) = (char)*puVar44;
          LIFT_LANE(auVar156, 0xd, 1) = 0;
          LIFT_LANE(auVar156, 0xe, 1) = *puVar49;
          LIFT_LANE(auVar156, 0xf, 1) = 0;
          LIFT_LANE(auVar157, 2, 1) = bVar94;
          LIFT_LANE(auVar157, 0, 2) = uVar151;
          LIFT_LANE(auVar157, 3, 1) = 0;
          LIFT_LANE(auVar157, 4, 1) = bVar115;
          LIFT_LANE(auVar157, 5, 1) = 0;
          LIFT_LANE(auVar157, 6, 1) = bVar134;
          LIFT_LANE(auVar157, 7, 1) = 0;
          LIFT_LANE(auVar157, 8, 1) = (char)*puVar36;
          LIFT_LANE(auVar157, 9, 1) = 0;
          LIFT_LANE(auVar157, 10, 1) = *puVar58;
          LIFT_LANE(auVar157, 0xb, 1) = 0;
          LIFT_LANE(auVar157, 0xc, 1) = (char)*puVar44;
          LIFT_LANE(auVar157, 0xd, 1) = 0;
          LIFT_LANE(auVar157, 0xe, 1) = *puVar49;
          LIFT_LANE(auVar157, 0xf, 1) = 0;
          auVar150 = NEON_ext(auVar156,auVar157,8,1);
          LIFT_LANE(auVar127, 0, 8) =
               CONCAT44(LIFT_LANE(auVar133, 4, 4) + (uint)*(unsigned char *)puVar31 * 0x24b + (uint)bVar94 * 0x72 + 500,
                        LIFT_LANE(auVar133, 0, 4) + (LIFT_LANE(auVar149, 0, 4) & 0xffff) * 0x24b + (uint)uVar151 * 0x72 +
                        500);
          LIFT_LANE(auVar127, 8, 4) = LIFT_LANE(auVar133, 8, 4) + (uint)*pbVar64 * 0x24b + (uint)bVar115 * 0x72 + 500;
          LIFT_LANE(auVar127, 12, 4) =
               LIFT_LANE(auVar133, 12, 4) + (uint)*(unsigned char *)puVar29 * 0x24b + (uint)bVar134 * 0x72 + 500;
          LIFT_LANE(auVar138, 0, 8) =
               CONCAT44(LIFT_LANE(auVar141, 4, 4) + (uint)*(unsigned char *)puVar37 * 0x24b + (uint)*pbVar62 * 0x72 + 500,
                        LIFT_LANE(auVar141, 0, 4) + (LIFT_LANE(auVar144, 0, 4) & 0xffff) * 0x24b +
                        (LIFT_LANE(auVar158, 0, 4) & 0xffff) * 0x72 + 500);
          LIFT_LANE(auVar138, 8, 4) =
               LIFT_LANE(auVar141, 8, 4) + (uint)*pbVar54 * 0x24b + (uint)*(unsigned char *)puVar39 * 0x72 + 500;
          LIFT_LANE(auVar138, 12, 4) =
               LIFT_LANE(auVar141, 12, 4) + (uint)*(unsigned char *)puVar40 * 0x24b + (uint)*pbVar69 * 0x72 + 500;
          LIFT_LANE(auVar132, 0, 8) =
               CONCAT44(LIFT_LANE(auVar146, 4, 4) + (uint)(ulong)LIFT_LANE(auVar147, 2, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar155, 2, 2) * 0x72
                        + 500,LIFT_LANE(auVar146, 0, 4) + (uint)(ulong)LIFT_LANE(auVar147, 0, 2) * 0x24b +
                              (uint)(ulong)LIFT_LANE(auVar155, 0, 2) * 0x72 + 500);
          LIFT_LANE(auVar132, 8, 4) =
               LIFT_LANE(auVar146, 8, 4) + (uint)(ulong)LIFT_LANE(auVar147, 4, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar155, 4, 2) * 0x72 + 500;
          LIFT_LANE(auVar132, 12, 4) =
               LIFT_LANE(auVar146, 12, 4) + (uint)(ulong)LIFT_LANE(auVar147, 6, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar155, 6, 2) * 0x72 + 500;
          auVar141 = NEON_umull(LIFT_LANE(auVar138, 0, 8),0x10624dd310624dd3,4);
          LIFT_LANE(auVar130, 0, 8) =
               CONCAT44(LIFT_LANE(auVar142, 4, 4) + (uint)(ulong)LIFT_LANE(auVar145, 2, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar150, 2, 2) * 0x72
                        + 500,LIFT_LANE(auVar142, 0, 4) + (uint)(ulong)LIFT_LANE(auVar145, 0, 2) * 0x24b +
                              (uint)(ulong)LIFT_LANE(auVar150, 0, 2) * 0x72 + 500);
          LIFT_LANE(auVar130, 8, 4) =
               LIFT_LANE(auVar142, 8, 4) + (uint)(ulong)LIFT_LANE(auVar145, 4, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar150, 4, 2) * 0x72 + 500;
          LIFT_LANE(auVar130, 12, 4) =
               LIFT_LANE(auVar142, 12, 4) + (uint)(ulong)LIFT_LANE(auVar145, 6, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar150, 6, 2) * 0x72 + 500;
          auVar142 = NEON_umull(LIFT_LANE(auVar127, 0, 8),0x10624dd310624dd3,4);
          auVar133 = NEON_umull(LIFT_LANE(auVar132, 0, 8),0x10624dd310624dd3,4);
          auVar146 = NEON_umull(LIFT_LANE(auVar130, 0, 8),0x10624dd310624dd3,4);
          puVar61[8] = (char)(LIFT_LANE(auVar142, 4, 4) >> 6);
          puVar61[9] = (char)(LIFT_LANE(auVar142, 12, 4) >> 6);
          puVar61[10] = (char)((LIFT_LANE(auVar127, 8, 8) & 0xffffffff) / 1000);
          puVar61[0xb] = (char)(LIFT_LANE(auVar127, 12, 4) / 1000);
          puVar61[0xc] = (char)(LIFT_LANE(auVar146, 4, 4) >> 6);
          puVar61[0xd] = (char)(LIFT_LANE(auVar146, 12, 4) >> 6);
          puVar61[0xe] = (char)((LIFT_LANE(auVar130, 8, 8) & 0xffffffff) / 1000);
          puVar61[0xf] = (char)(LIFT_LANE(auVar130, 8, 8) / 0x3e800000000);
          *puVar61 = (char)(LIFT_LANE(auVar141, 4, 4) >> 6);
          puVar61[1] = (char)(LIFT_LANE(auVar141, 12, 4) >> 6);
          puVar61[2] = (char)((LIFT_LANE(auVar138, 8, 8) & 0xffffffff) / 1000);
          puVar61[3] = (char)(LIFT_LANE(auVar138, 12, 4) / 1000);
          puVar61[4] = (char)(LIFT_LANE(auVar133, 4, 4) >> 6);
          puVar61[5] = (char)(LIFT_LANE(auVar133, 12, 4) >> 6);
          puVar61[6] = (char)((LIFT_LANE(auVar132, 8, 8) & 0xffffffff) / 1000);
          puVar61[7] = (char)(LIFT_LANE(auVar132, 8, 8) / 0x3e800000000);
          puVar61 = (undefined1 *)(puVar61 + 0x10);
        } while (uVar78 != 0);
        if (uVar1 == uVar80) {
          return 6;
        }
      }
      do {
        pbVar62 = (byte *)((long)param_1 + lVar76);
        lVar76 = lVar76 + 3;
        *puVar52 = (char)((ulong)((uint)pbVar62[1] * 0x24b + (uint)*pbVar62 * 299 +
                                  (uint)pbVar62[2] * 0x72 + 500) / 1000);
        puVar52 = (undefined1 *)(puVar52 + 1);
      } while (lVar76 < (long)(param_2 - 2));
    }
    return 6;
  case 7:
    sVar74 = ((long)param_2 / 3) * 2;
    *param_5 = sVar74;
    puVar61 = (undefined1 *)(malloc(sVar74));
    *param_4 = (undefined8)(puVar61);
    if (0 < (long)(param_2 - 2)) {
      uVar78 = (param_2 - 3) / 3;
      uVar1 = uVar78 + 1;
      if ((uVar1 < 0x10) ||
         (((void *)puVar61 < (undefined1 *)((long)param_1 + uVar78 * 3 + 3) &&
          (param_1 < puVar61 + uVar78 * 2 + 2)))) {
        lVar76 = 0;
        puVar52 = (undefined1 *)(puVar61);
      }
      else {
        uVar80 = uVar1 & 0x7ffffffffffffff0;
        puVar52 = (undefined1 *)(puVar61 + uVar80 * 2);
        lVar76 = uVar80 * 3;
        uVar78 = uVar80;
        puVar73 = (ushort *)(param_1);
        do {
          uVar151 = *puVar73;
          pbVar63 = (byte *)((long)puVar73 + 1);
          puVar28 = (ushort *)(puVar73 + 1);
          puVar60 = (undefined1 *)((long)puVar73 + 3);
          bVar94 = (byte)puVar73[2];
          pbVar64 = (byte *)((long)puVar73 + 5);
          puVar46 = (ushort *)(puVar73 + 3);
          bVar115 = *(byte *)((long)puVar73 + 7);
          puVar37 = (ushort *)(puVar73 + 4);
          puVar48 = (undefined1 *)((long)puVar73 + 9);
          bVar134 = (byte)puVar73[5];
          pbVar65 = (byte *)((long)puVar73 + 0xb);
          puVar44 = (ushort *)(puVar73 + 6);
          puVar49 = (undefined1 *)((long)puVar73 + 0xd);
          puVar43 = (ushort *)(puVar73 + 7);
          puVar50 = (undefined1 *)((long)puVar73 + 0xf);
          puVar42 = (ushort *)(puVar73 + 8);
          puVar51 = (undefined1 *)((long)puVar73 + 0x11);
          puVar41 = (ushort *)(puVar73 + 9);
          puVar66 = (undefined1 *)((long)puVar73 + 0x13);
          puVar40 = (ushort *)(puVar73 + 10);
          puVar67 = (undefined1 *)((long)puVar73 + 0x15);
          puVar39 = (ushort *)(puVar73 + 0xb);
          puVar68 = (undefined1 *)((long)puVar73 + 0x17);
          puVar38 = (ushort *)(puVar73 + 0xc);
          pbVar69 = (byte *)((long)puVar73 + 0x19);
          puVar77 = (ushort *)(puVar73 + 0xd);
          puVar70 = (undefined1 *)((long)puVar73 + 0x1b);
          puVar45 = (ushort *)(puVar73 + 0xe);
          pbVar54 = (byte *)((long)puVar73 + 0x1d);
          puVar81 = (ushort *)(puVar73 + 0xf);
          pbVar59 = (byte *)((long)puVar73 + 0x1f);
          puVar35 = (ushort *)(puVar73 + 0x10);
          puVar71 = (undefined1 *)((long)puVar73 + 0x21);
          puVar34 = (ushort *)(puVar73 + 0x11);
          pbVar62 = (byte *)((long)puVar73 + 0x23);
          puVar33 = (ushort *)(puVar73 + 0x12);
          puVar72 = (undefined1 *)((long)puVar73 + 0x25);
          puVar32 = (ushort *)(puVar73 + 0x13);
          puVar58 = (undefined1 *)((long)puVar73 + 0x27);
          puVar31 = (ushort *)(puVar73 + 0x14);
          puVar55 = (undefined1 *)((long)puVar73 + 0x29);
          puVar30 = (ushort *)(puVar73 + 0x15);
          puVar53 = (undefined1 *)((long)puVar73 + 0x2b);
          puVar29 = (ushort *)(puVar73 + 0x16);
          puVar56 = (undefined1 *)((long)puVar73 + 0x2d);
          puVar36 = (ushort *)(puVar73 + 0x17);
          puVar57 = (undefined1 *)((long)puVar73 + 0x2f);
          puVar73 = (ushort *)(puVar73 + 0x18);
          uVar78 = uVar78 - 0x10;
          LIFT_LANE(auVar154, 0, 8) =
               CONCAT17(0,CONCAT16(*puVar48,(uint6)CONCAT14((char)*puVar46,
                                                            (uint)CONCAT12(*puVar60,(ushort)(byte)
                                                  uVar151))));
          LIFT_LANE(auVar154, 8, 1) = (char)*puVar44;
          LIFT_LANE(auVar154, 9, 1) = 0;
          LIFT_LANE(auVar154, 10, 1) = *puVar50;
          LIFT_LANE(auVar154, 0xb, 1) = 0;
          LIFT_LANE(auVar154, 0xc, 1) = (char)*puVar41;
          LIFT_LANE(auVar154, 0xd, 1) = 0;
          LIFT_LANE(auVar154, 0xe, 1) = *puVar67;
          LIFT_LANE(auVar154, 0xf, 1) = 0;
          LIFT_LANE(auVar133, 0, 8) =
               CONCAT17(0,CONCAT16(*puVar71,(uint6)CONCAT14((char)*puVar81,
                                                            (uint)CONCAT12(*puVar70,(ushort)(byte)*
                                                  puVar38))));
          LIFT_LANE(auVar133, 8, 1) = (char)*puVar33;
          LIFT_LANE(auVar133, 9, 1) = 0;
          LIFT_LANE(auVar133, 10, 1) = *puVar58;
          LIFT_LANE(auVar133, 0xb, 1) = 0;
          LIFT_LANE(auVar133, 0xc, 1) = (char)*puVar30;
          LIFT_LANE(auVar133, 0xd, 1) = 0;
          LIFT_LANE(auVar133, 0xe, 1) = *puVar56;
          LIFT_LANE(auVar133, 0xf, 1) = 0;
          uVar151 = (decltype(uVar151))CONCAT11(0,*pbVar63);
          LIFT_LANE(auVar153, 0, 4) = CONCAT13(0,CONCAT12(*pbVar54,(ushort)*(unsigned char *)puVar77));
          LIFT_LANE(auVar153, 4, 1) = *(unsigned char *)puVar35;
          LIFT_LANE(auVar153, 5, 1) = 0;
          LIFT_LANE(auVar153, 6, 1) = *pbVar62;
          LIFT_LANE(auVar153, 7, 1) = 0;
          LIFT_LANE(auVar153, 8, 1) = (char)*puVar32;
          LIFT_LANE(auVar153, 9, 1) = 0;
          LIFT_LANE(auVar153, 10, 1) = *puVar55;
          LIFT_LANE(auVar153, 0xb, 1) = 0;
          LIFT_LANE(auVar153, 0xc, 1) = (char)*puVar29;
          LIFT_LANE(auVar153, 0xd, 1) = 0;
          LIFT_LANE(auVar153, 0xe, 1) = *puVar57;
          LIFT_LANE(auVar153, 0xf, 1) = 0;
          LIFT_LANE(auVar147, 0, 4) = CONCAT13(0,CONCAT12(*pbVar64,(ushort)*(unsigned char *)puVar28));
          LIFT_LANE(auVar147, 4, 1) = *(unsigned char *)puVar37;
          LIFT_LANE(auVar147, 5, 1) = 0;
          LIFT_LANE(auVar147, 6, 1) = *pbVar65;
          LIFT_LANE(auVar147, 7, 1) = 0;
          LIFT_LANE(auVar147, 8, 1) = (char)*puVar43;
          LIFT_LANE(auVar147, 9, 1) = 0;
          LIFT_LANE(auVar147, 10, 1) = *puVar51;
          LIFT_LANE(auVar147, 0xb, 1) = 0;
          LIFT_LANE(auVar147, 0xc, 1) = (char)*puVar40;
          LIFT_LANE(auVar147, 0xd, 1) = 0;
          LIFT_LANE(auVar147, 0xe, 1) = *puVar68;
          LIFT_LANE(auVar147, 0xf, 1) = 0;
          auVar145 = NEON_ext(auVar154,auVar154,8,1);
          auVar150 = NEON_umull(LIFT_LANE(auVar154, 0, 8),0x12b012b012b012b,2);
          LIFT_LANE(auVar152, 0, 4) = CONCAT13(0,CONCAT12(*(unsigned char *)puVar45,(ushort)*pbVar69));
          LIFT_LANE(auVar152, 4, 1) = *pbVar59;
          LIFT_LANE(auVar152, 5, 1) = 0;
          LIFT_LANE(auVar152, 6, 1) = *(unsigned char *)puVar34;
          LIFT_LANE(auVar152, 7, 1) = 0;
          LIFT_LANE(auVar152, 8, 1) = *puVar72;
          LIFT_LANE(auVar152, 9, 1) = 0;
          LIFT_LANE(auVar152, 10, 1) = (char)*puVar31;
          LIFT_LANE(auVar152, 0xb, 1) = 0;
          LIFT_LANE(auVar152, 0xc, 1) = *puVar53;
          LIFT_LANE(auVar152, 0xd, 1) = 0;
          LIFT_LANE(auVar152, 0xe, 1) = (char)*puVar36;
          LIFT_LANE(auVar152, 0xf, 1) = 0;
          auVar141 = NEON_ext(auVar133,auVar133,8,1);
          auVar133 = NEON_umull(LIFT_LANE(auVar133, 0, 8),0x12b012b012b012b,2);
          LIFT_LANE(auVar142, 2, 1) = bVar94;
          LIFT_LANE(auVar142, 0, 2) = uVar151;
          LIFT_LANE(auVar142, 3, 1) = 0;
          LIFT_LANE(auVar142, 4, 1) = bVar115;
          LIFT_LANE(auVar142, 5, 1) = 0;
          LIFT_LANE(auVar142, 6, 1) = bVar134;
          LIFT_LANE(auVar142, 7, 1) = 0;
          LIFT_LANE(auVar142, 8, 1) = *puVar49;
          LIFT_LANE(auVar142, 9, 1) = 0;
          LIFT_LANE(auVar142, 10, 1) = (char)*puVar42;
          LIFT_LANE(auVar142, 0xb, 1) = 0;
          LIFT_LANE(auVar142, 0xc, 1) = *puVar66;
          LIFT_LANE(auVar142, 0xd, 1) = 0;
          LIFT_LANE(auVar142, 0xe, 1) = (char)*puVar39;
          LIFT_LANE(auVar142, 0xf, 1) = 0;
          LIFT_LANE(auVar146, 2, 1) = bVar94;
          LIFT_LANE(auVar146, 0, 2) = uVar151;
          LIFT_LANE(auVar146, 3, 1) = 0;
          LIFT_LANE(auVar146, 4, 1) = bVar115;
          LIFT_LANE(auVar146, 5, 1) = 0;
          LIFT_LANE(auVar146, 6, 1) = bVar134;
          LIFT_LANE(auVar146, 7, 1) = 0;
          LIFT_LANE(auVar146, 8, 1) = *puVar49;
          LIFT_LANE(auVar146, 9, 1) = 0;
          LIFT_LANE(auVar146, 10, 1) = (char)*puVar42;
          LIFT_LANE(auVar146, 0xb, 1) = 0;
          LIFT_LANE(auVar146, 0xc, 1) = *puVar66;
          LIFT_LANE(auVar146, 0xd, 1) = 0;
          LIFT_LANE(auVar146, 0xe, 1) = (char)*puVar39;
          LIFT_LANE(auVar146, 0xf, 1) = 0;
          auVar154 = NEON_ext(auVar142,auVar146,8,1);
          auVar146 = NEON_umull(LIFT_LANE(auVar145, 0, 8),0x12b012b012b012b,2);
          auVar156 = NEON_ext(auVar152,auVar152,8,1);
          auVar158 = NEON_ext(auVar147,auVar147,8,1);
          auVar142 = NEON_umull(LIFT_LANE(auVar141, 0, 8),0x12b012b012b012b,2);
          auVar157 = NEON_ext(auVar153,auVar153,8,1);
          LIFT_LANE(auVar145, 0, 8) =
               CONCAT44(LIFT_LANE(auVar150, 4, 4) + (uint)bVar94 * 0x24b + (uint)*pbVar64 * 0x72 + 500,
                        LIFT_LANE(auVar150, 0, 4) + (uint)uVar151 * 0x24b + (LIFT_LANE(auVar147, 0, 4) & 0xffff) * 0x72 +
                        500);
          LIFT_LANE(auVar145, 8, 4) =
               LIFT_LANE(auVar150, 8, 4) + (uint)bVar115 * 0x24b + (uint)*(unsigned char *)puVar37 * 0x72 + 500;
          LIFT_LANE(auVar145, 12, 4) = LIFT_LANE(auVar150, 12, 4) + (uint)bVar134 * 0x24b + (uint)*pbVar65 * 0x72 + 500;
          LIFT_LANE(auVar141, 0, 8) =
               CONCAT44(LIFT_LANE(auVar133, 4, 4) + (uint)*(unsigned char *)puVar45 * 0x24b + (uint)*pbVar54 * 0x72 + 500,
                        LIFT_LANE(auVar133, 0, 4) + (LIFT_LANE(auVar152, 0, 4) & 0xffff) * 0x24b +
                        (LIFT_LANE(auVar153, 0, 4) & 0xffff) * 0x72 + 500);
          LIFT_LANE(auVar141, 8, 4) =
               LIFT_LANE(auVar133, 8, 4) + (uint)*pbVar59 * 0x24b + (uint)*(unsigned char *)puVar35 * 0x72 + 500;
          LIFT_LANE(auVar141, 12, 4) =
               LIFT_LANE(auVar133, 12, 4) + (uint)*(unsigned char *)puVar34 * 0x24b + (uint)*pbVar62 * 0x72 + 500;
          LIFT_LANE(auVar155, 0, 8) =
               CONCAT44(LIFT_LANE(auVar146, 4, 4) + (uint)(ulong)LIFT_LANE(auVar154, 2, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar158, 2, 2) * 0x72
                        + 500,LIFT_LANE(auVar146, 0, 4) + (uint)(ulong)LIFT_LANE(auVar154, 0, 2) * 0x24b +
                              (uint)(ulong)LIFT_LANE(auVar158, 0, 2) * 0x72 + 500);
          LIFT_LANE(auVar155, 8, 4) =
               LIFT_LANE(auVar146, 8, 4) + (uint)(ulong)LIFT_LANE(auVar154, 4, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar158, 4, 2) * 0x72 + 500;
          LIFT_LANE(auVar155, 12, 4) =
               LIFT_LANE(auVar146, 12, 4) + (uint)(ulong)LIFT_LANE(auVar154, 6, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar158, 6, 2) * 0x72 + 500;
          auVar146 = NEON_umull(LIFT_LANE(auVar145, 0, 8),0x10624dd310624dd3,4);
          LIFT_LANE(auVar150, 0, 8) =
               CONCAT44(LIFT_LANE(auVar142, 4, 4) + (uint)(ulong)LIFT_LANE(auVar156, 2, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar157, 2, 2) * 0x72
                        + 500,LIFT_LANE(auVar142, 0, 4) + (uint)(ulong)LIFT_LANE(auVar156, 0, 2) * 0x24b +
                              (uint)(ulong)LIFT_LANE(auVar157, 0, 2) * 0x72 + 500);
          LIFT_LANE(auVar150, 8, 4) =
               LIFT_LANE(auVar142, 8, 4) + (uint)(ulong)LIFT_LANE(auVar156, 4, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar157, 4, 2) * 0x72 + 500;
          LIFT_LANE(auVar150, 12, 4) =
               LIFT_LANE(auVar142, 12, 4) + (uint)(ulong)LIFT_LANE(auVar156, 6, 2) * 0x24b + (uint)(ulong)LIFT_LANE(auVar157, 6, 2) * 0x72 + 500;
          auVar142 = NEON_umull(LIFT_LANE(auVar141, 0, 8),0x10624dd310624dd3,4);
          auVar147 = NEON_umull(LIFT_LANE(auVar155, 0, 8),0x10624dd310624dd3,4);
          auVar133 = NEON_umull(LIFT_LANE(auVar150, 0, 8),0x10624dd310624dd3,4);
          *puVar61 = (char)(LIFT_LANE(auVar146, 4, 4) >> 6);
          puVar61[1] = 0xff;
          puVar61[2] = (char)(LIFT_LANE(auVar146, 12, 4) >> 6);
          puVar61[3] = 0xff;
          puVar61[4] = (char)((LIFT_LANE(auVar145, 8, 8) & 0xffffffff) / 1000);
          puVar61[5] = 0xff;
          puVar61[6] = (char)(LIFT_LANE(auVar145, 12, 4) / 1000);
          puVar61[7] = 0xff;
          puVar61[8] = (char)(LIFT_LANE(auVar147, 4, 4) >> 6);
          puVar61[9] = 0xff;
          puVar61[10] = (char)(LIFT_LANE(auVar147, 12, 4) >> 6);
          puVar61[0xb] = 0xff;
          puVar61[0xc] = (char)((LIFT_LANE(auVar155, 8, 8) & 0xffffffff) / 1000);
          puVar61[0xd] = 0xff;
          puVar61[0xe] = (char)(LIFT_LANE(auVar155, 8, 8) / 0x3e800000000);
          puVar61[0xf] = 0xff;
          puVar61[0x10] = (char)(LIFT_LANE(auVar142, 4, 4) >> 6);
          puVar61[0x11] = 0xff;
          puVar61[0x12] = (char)(LIFT_LANE(auVar142, 12, 4) >> 6);
          puVar61[0x13] = 0xff;
          puVar61[0x14] = (char)((LIFT_LANE(auVar141, 8, 8) & 0xffffffff) / 1000);
          puVar61[0x15] = 0xff;
          puVar61[0x16] = (char)((uint)((ulong)LIFT_LANE(auVar141, 12, 4) * 0x10624dd3 >> 0x10) >> 0x16);
          puVar61[0x17] = 0xff;
          puVar61[0x18] = (char)(LIFT_LANE(auVar133, 4, 4) >> 6);
          puVar61[0x19] = 0xff;
          puVar61[0x1a] = (char)(LIFT_LANE(auVar133, 12, 4) >> 6);
          puVar61[0x1b] = 0xff;
          puVar61[0x1c] = (char)((LIFT_LANE(auVar150, 8, 8) & 0xffffffff) / 1000);
          puVar61[0x1d] = 0xff;
          puVar61[0x1e] = (char)(LIFT_LANE(auVar150, 8, 8) / 0x3e800000000);
          puVar61[0x1f] = 0xff;
          puVar61 = (undefined1 *)(puVar61 + 0x20);
        } while (uVar78 != 0);
        if (uVar1 == uVar80) {
          return 7;
        }
      }
      do {
        pbVar62 = (byte *)((long)param_1 + lVar76);
        bVar94 = pbVar62[1];
        bVar115 = *pbVar62;
        bVar134 = pbVar62[2];
        lVar76 = lVar76 + 3;
        puVar52[1] = 0xff;
        *puVar52 = (char)((ulong)((uint)bVar94 * 0x24b + (uint)bVar115 * 299 + (uint)bVar134 * 0x72
                                 + 500) / 1000);
        puVar52 = (undefined1 *)(puVar52 + 2);
      } while (lVar76 < (long)(param_2 - 2));
    }
    return 7;
  case 8:
    sVar74 = ((long)param_2 / 3) * 2;
    *param_5 = sVar74;
    puVar75 = (ulong *)(malloc(sVar74));
    *param_4 = (undefined8)(puVar75);
    if (0 < (long)(param_2 - 2)) {
      uVar78 = (param_2 - 3) / 3;
      uVar1 = uVar78 + 1;
      if ((uVar1 < 8) ||
         (((void *)puVar75 < (ulong *)((long)param_1 + uVar78 * 3 + 3) &&
          (param_1 < (ushort *)((long)puVar75 + uVar78 * 2 + 2))))) {
        lVar76 = 0;
        puVar79 = (ulong *)(puVar75);
      }
      else {
        uVar80 = uVar1 & 0x7ffffffffffffff8;
        puVar79 = (ulong *)((long)puVar75 + uVar80 * 2);
        lVar76 = uVar80 * 3;
        uVar78 = uVar80;
        puVar73 = (ushort *)(param_1);
        do {
          uVar151 = *puVar73;
          puVar61 = (undefined1 *)((long)puVar73 + 1);
          uVar27 = puVar73[1];
          puVar52 = (undefined1 *)((long)puVar73 + 3);
          puVar77 = (ushort *)(puVar73 + 2);
          puVar53 = (undefined1 *)((long)puVar73 + 5);
          puVar81 = (ushort *)(puVar73 + 3);
          puVar55 = (undefined1 *)((long)puVar73 + 7);
          puVar35 = (ushort *)(puVar73 + 4);
          puVar56 = (undefined1 *)((long)puVar73 + 9);
          puVar34 = (ushort *)(puVar73 + 5);
          puVar57 = (undefined1 *)((long)puVar73 + 0xb);
          puVar33 = (ushort *)(puVar73 + 6);
          puVar58 = (undefined1 *)((long)puVar73 + 0xd);
          puVar32 = (ushort *)(puVar73 + 7);
          puVar60 = (undefined1 *)((long)puVar73 + 0xf);
          puVar31 = (ushort *)(puVar73 + 8);
          puVar48 = (undefined1 *)((long)puVar73 + 0x11);
          puVar30 = (ushort *)(puVar73 + 9);
          puVar49 = (undefined1 *)((long)puVar73 + 0x13);
          puVar29 = (ushort *)(puVar73 + 10);
          puVar50 = (undefined1 *)((long)puVar73 + 0x15);
          puVar28 = (ushort *)(puVar73 + 0xb);
          puVar51 = (undefined1 *)((long)puVar73 + 0x17);
          puVar73 = (ushort *)(puVar73 + 0xc);
          uVar78 = uVar78 - 8;
          uVar123 = (decltype(uVar123))CONCAT17(*puVar50,CONCAT16((char)*puVar30,
                                               CONCAT15(*puVar60,CONCAT14((char)*puVar33,
                                                                          CONCAT13(*puVar56,CONCAT12
                                                  ((char)*puVar81,CONCAT11(*puVar52,(char)uVar151)))
                                                  )))) & 0xf0f0f0f0f0f0f0f0;
          uVar128 = (decltype(uVar128))CONCAT17((char)*puVar28,
                             CONCAT16(*puVar49,CONCAT15((char)*puVar31,
                                                        CONCAT14(*puVar58,CONCAT13((char)*puVar34,
                                                                                   CONCAT12(*puVar55
                                                  ,CONCAT11((char)*puVar77,*puVar61))))))) &
                    0xf0f0f0f0f0f0f0f0;
          uVar122 = (decltype(uVar122))CONCAT17(*puVar51,CONCAT16((char)*puVar29,
                                               CONCAT15(*puVar48,CONCAT14((char)*puVar32,
                                                                          CONCAT13(*puVar57,CONCAT12
                                                  ((char)*puVar35,CONCAT11(*puVar53,(char)uVar27))))
                                                  )));
          uVar124 = uVar122 | 0xf0f0f0f0f;
          uVar122 = uVar122 | 0xf0f0f0f0f0f0f;
          puVar75[1] = CONCAT17((byte)(uVar123 >> 0x38) |
                                (byte)((ushort)((ushort)(byte)(uVar128 >> 0x38) << 4) >> 8),
                                CONCAT16(*puVar51,CONCAT15((byte)(uVar123 >> 0x30) |
                                                           (byte)((ushort)((ushort)(byte)(uVar128 >>
                                                                                         0x30) << 4)
                                                                 >> 8),
                                                           CONCAT14((char)(uVar122 >> 0x30),
                                                                    CONCAT13((byte)(uVar123 >> 0x28)
                                                                             | (byte)((ushort)((
                                                  ushort)(byte)(uVar128 >> 0x28) << 4) >> 8),
                                                  CONCAT12((char)(uVar122 >> 0x28),
                                                           CONCAT11((byte)(uVar123 >> 0x20) |
                                                                    (byte)((ushort)((ushort)(byte)(
                                                  uVar128 >> 0x20) << 4) >> 8),
                                                  (char)(uVar124 >> 0x20)))))))) | 0xf000000000000;
          *puVar75 = CONCAT17((byte)(uVar123 >> 0x18) |
                              (byte)((ushort)((ushort)(byte)(uVar128 >> 0x18) << 4) >> 8),
                              CONCAT16((char)(uVar124 >> 0x18),
                                       CONCAT15((byte)(uVar123 >> 0x10) |
                                                (byte)((ushort)((ushort)(byte)(uVar128 >> 0x10) << 4
                                                               ) >> 8),
                                                CONCAT14((char)(uVar124 >> 0x10),
                                                         CONCAT13((byte)(uVar123 >> 8) |
                                                                  (byte)((ushort)((ushort)(byte)(
                                                  uVar128 >> 8) << 4) >> 8),
                                                  CONCAT12((char)(uVar124 >> 8),
                                                           CONCAT11((byte)uVar123 |
                                                                    (byte)((ushort)((ushort)(byte)
                                                  uVar128 << 4) >> 8),(char)uVar27))))))) | 0xf;
          puVar75 = (ulong *)(puVar75 + 2);
        } while (uVar78 != 0);
        if (uVar1 == uVar80) {
          return 8;
        }
      }
      do {
        pbVar62 = (byte *)((long)param_1 + lVar76);
        lVar76 = lVar76 + 3;
        *(ushort *)puVar79 =
             (ushort)(*pbVar62 >> 4) << 0xc | CONCAT11(pbVar62[1] >> 4,pbVar62[2]) | 0xf;
        puVar79 = (ulong *)((long)puVar79 + 2);
      } while (lVar76 < (long)(param_2 - 2));
    }
    return 8;
  case 9:
    *param_5 = param_2;
    puVar75 = (ulong *)(malloc(param_2));
    *param_4 = (undefined8)(puVar75);
    if (0 < (long)(param_2 - 2)) {
      uVar78 = (param_2 - 3) / 3;
      uVar1 = uVar78 + 1;
      if ((uVar1 < 8) ||
         (((void *)puVar75 < (ulong *)((long)param_1 + uVar78 * 3 + 3) &&
          (param_1 < (ushort *)((long)puVar75 + uVar78 * 2 + 2))))) {
        lVar76 = 0;
        puVar79 = (ulong *)(puVar75);
      }
      else {
        uVar80 = uVar1 & 0x7ffffffffffffff8;
        puVar79 = (ulong *)((long)puVar75 + uVar80 * 2);
        lVar76 = uVar80 * 3;
        uVar78 = uVar80;
        puVar73 = (ushort *)(param_1);
        do {
          uVar151 = *puVar73;
          puVar52 = (undefined1 *)((long)puVar73 + 1);
          puVar77 = (ushort *)(puVar73 + 1);
          puVar53 = (undefined1 *)((long)puVar73 + 3);
          puVar81 = (ushort *)(puVar73 + 2);
          pbVar54 = (byte *)((long)puVar73 + 5);
          puVar35 = (ushort *)(puVar73 + 3);
          puVar55 = (undefined1 *)((long)puVar73 + 7);
          puVar34 = (ushort *)(puVar73 + 4);
          puVar56 = (undefined1 *)((long)puVar73 + 9);
          puVar33 = (ushort *)(puVar73 + 5);
          bVar115 = *(byte *)((long)puVar73 + 0xb);
          puVar32 = (ushort *)(puVar73 + 6);
          puVar57 = (undefined1 *)((long)puVar73 + 0xd);
          puVar31 = (ushort *)(puVar73 + 7);
          puVar58 = (undefined1 *)((long)puVar73 + 0xf);
          puVar30 = (ushort *)(puVar73 + 8);
          pbVar59 = (byte *)((long)puVar73 + 0x11);
          puVar29 = (ushort *)(puVar73 + 9);
          puVar60 = (undefined1 *)((long)puVar73 + 0x13);
          puVar28 = (ushort *)(puVar73 + 10);
          puVar61 = (undefined1 *)((long)puVar73 + 0x15);
          puVar36 = (ushort *)(puVar73 + 0xb);
          pbVar62 = (byte *)((long)puVar73 + 0x17);
          puVar73 = (ushort *)(puVar73 + 0xc);
          uVar78 = uVar78 - 8;
          uVar122 = (decltype(uVar122))CONCAT17(*puVar61,CONCAT16((char)*puVar29,
                                               CONCAT15(*puVar58,CONCAT14((char)*puVar32,
                                                                          CONCAT13(*puVar56,CONCAT12
                                                  ((char)*puVar35,CONCAT11(*puVar53,(char)uVar151)))
                                                  )))) & 0xf8f8f8f8f8f8f8f8;
          uVar124 = (decltype(uVar124))CONCAT17((char)*puVar36,
                             CONCAT16(*puVar60,CONCAT15((char)*puVar30,
                                                        CONCAT14(*puVar57,CONCAT13((char)*puVar33,
                                                                                   CONCAT12(*puVar55
                                                  ,CONCAT11((char)*puVar81,*puVar52))))))) &
                    0xf8f8f8f8f8f8f8f8;
          bVar94 = *pbVar54 >> 2;
          sVar113 = (ushort)(byte)uVar124 << 3;
          sVar114 = (ushort)(byte)(uVar124 >> 8) << 3;
          sVar116 = (ushort)(byte)(uVar124 >> 0x10) << 3;
          sVar117 = (ushort)(byte)(uVar124 >> 0x18) << 3;
          sVar118 = (ushort)(byte)(uVar124 >> 0x20) << 3;
          sVar119 = (ushort)(byte)(uVar124 >> 0x28) << 3;
          sVar120 = (ushort)(byte)(uVar124 >> 0x30) << 3;
          sVar121 = (ushort)(byte)(uVar124 >> 0x38) << 3;
          uVar4 = (decltype(uVar4))CONCAT12(bVar94,CONCAT11(bVar94,(char)(((ulong)CONCAT16(*(unsigned char *)puVar28,
                                                                          CONCAT15(*pbVar59,CONCAT14
                                                  (*(unsigned char *)puVar31,
                                                   CONCAT13(bVar115,CONCAT12(*(unsigned char *)puVar34,
                                                                             CONCAT11(*pbVar54,(char
                                                  )*puVar77)))))) & 0xfc) >> 2))) & 0xff00ff;
          uVar91 = (decltype(uVar91))CONCAT11((byte)uVar122 | (byte)((ushort)sVar113 >> 8),(byte)sVar113 | (byte)uVar4
                           );
          uVar92 = (decltype(uVar92))CONCAT13((byte)(uVar122 >> 8) | (byte)((ushort)sVar114 >> 8),
                            CONCAT12((byte)sVar114 | (byte)(uVar4 >> 0x10),uVar91));
          uVar93 = (decltype(uVar93))CONCAT15((byte)(uVar122 >> 0x10) | (byte)((ushort)sVar116 >> 8),
                            CONCAT14((byte)sVar116 | *(unsigned char *)puVar34 >> 2,uVar92));
          uVar99 = (decltype(uVar99))CONCAT11((byte)(uVar122 >> 0x20) | (byte)((ushort)sVar118 >> 8),
                            (byte)sVar118 | *(unsigned char *)puVar31 >> 2);
          uVar100 = (decltype(uVar100))CONCAT13((byte)(uVar122 >> 0x28) | (byte)((ushort)sVar119 >> 8),
                             CONCAT12((byte)sVar119 | *pbVar59 >> 2,uVar99));
          uVar101 = (decltype(uVar101))CONCAT15((byte)(uVar122 >> 0x30) | (byte)((ushort)sVar120 >> 8),
                             CONCAT14((byte)sVar120 | *(unsigned char *)puVar28 >> 2,uVar100));
          puVar75[1] = CONCAT26((short)(CONCAT17((byte)(uVar122 >> 0x38) |
                                                 (byte)((ushort)sVar121 >> 8),
                                                 CONCAT16((byte)sVar121 | *pbVar62 >> 2,uVar101)) >>
                                       0x30),
                                CONCAT24((short)((uint6)uVar101 >> 0x20),
                                         CONCAT22((short)((uint)uVar100 >> 0x10),uVar99))) |
                       0x1000100010001;
          *puVar75 = CONCAT26((short)(CONCAT17((byte)(uVar122 >> 0x18) |
                                               (byte)((ushort)sVar117 >> 8),
                                               CONCAT16((byte)sVar117 | bVar115 >> 2,uVar93)) >>
                                     0x30),
                              CONCAT24((short)((uint6)uVar93 >> 0x20),
                                       CONCAT22((short)((uint)uVar92 >> 0x10),uVar91))) |
                     0x1000100010001;
          puVar75 = (ulong *)(puVar75 + 2);
        } while (uVar78 != 0);
        if (uVar1 == uVar80) {
          return 9;
        }
      }
      do {
        pbVar62 = (byte *)((long)param_1 + lVar76);
        lVar76 = lVar76 + 3;
        *(ushort *)puVar79 =
             (pbVar62[1] & 0xf8) << 3 | (ushort)(*pbVar62 >> 3) << 0xb | (ushort)(pbVar62[2] >> 2) |
             1;
        puVar79 = (ulong *)((long)puVar79 + 2);
      } while (lVar76 < (long)(param_2 - 2));
    }
    return 9;
  }
  sVar74 = ((long)param_2 / 3) * 4;
  *param_5 = sVar74;
  puVar61 = (undefined1 *)(malloc(sVar74));
  *param_4 = (undefined8)(puVar61);
  if (0 < (long)(param_2 - 2)) {
    uVar78 = (param_2 - 3) / 3;
    uVar1 = uVar78 + 1;
    if ((uVar1 < 0x10) ||
       (((void *)puVar61 < (undefined1 *)((long)param_1 + uVar78 * 3 + 3) &&
        (param_1 < puVar61 + uVar78 * 4 + 4)))) {
      lVar76 = 0;
      puVar52 = (undefined1 *)(puVar61);
    }
    else {
      uVar80 = uVar1 & 0x7ffffffffffffff0;
      puVar52 = (undefined1 *)(puVar61 + uVar80 * 4);
      lVar76 = uVar80 * 3;
      uVar78 = uVar80;
      puVar73 = (ushort *)(param_1);
      do {
        uVar151 = *puVar73;
        uVar90 = *(undefined1 *)((long)puVar73 + 1);
        uVar27 = puVar73[1];
        uVar82 = *(undefined1 *)((long)puVar73 + 3);
        uVar26 = puVar73[2];
        uVar105 = *(undefined1 *)((long)puVar73 + 5);
        uVar5 = puVar73[3];
        uVar95 = *(undefined1 *)((long)puVar73 + 7);
        uVar6 = puVar73[4];
        uVar83 = *(undefined1 *)((long)puVar73 + 9);
        uVar7 = puVar73[5];
        uVar106 = *(undefined1 *)((long)puVar73 + 0xb);
        uVar8 = puVar73[6];
        uVar96 = *(undefined1 *)((long)puVar73 + 0xd);
        uVar9 = puVar73[7];
        uVar84 = *(undefined1 *)((long)puVar73 + 0xf);
        uVar10 = puVar73[8];
        uVar107 = *(undefined1 *)((long)puVar73 + 0x11);
        uVar11 = puVar73[9];
        uVar97 = *(undefined1 *)((long)puVar73 + 0x13);
        uVar12 = puVar73[10];
        uVar85 = *(undefined1 *)((long)puVar73 + 0x15);
        uVar13 = puVar73[0xb];
        uVar108 = *(undefined1 *)((long)puVar73 + 0x17);
        uVar14 = puVar73[0xc];
        uVar98 = *(undefined1 *)((long)puVar73 + 0x19);
        uVar15 = puVar73[0xd];
        uVar86 = *(undefined1 *)((long)puVar73 + 0x1b);
        uVar16 = puVar73[0xe];
        uVar109 = *(undefined1 *)((long)puVar73 + 0x1d);
        uVar17 = puVar73[0xf];
        uVar102 = *(undefined1 *)((long)puVar73 + 0x1f);
        uVar18 = puVar73[0x10];
        uVar87 = *(undefined1 *)((long)puVar73 + 0x21);
        uVar19 = puVar73[0x11];
        uVar110 = *(undefined1 *)((long)puVar73 + 0x23);
        uVar20 = puVar73[0x12];
        uVar103 = *(undefined1 *)((long)puVar73 + 0x25);
        uVar21 = puVar73[0x13];
        uVar88 = *(undefined1 *)((long)puVar73 + 0x27);
        uVar22 = puVar73[0x14];
        uVar111 = *(undefined1 *)((long)puVar73 + 0x29);
        uVar23 = puVar73[0x15];
        uVar104 = *(undefined1 *)((long)puVar73 + 0x2b);
        uVar24 = puVar73[0x16];
        uVar89 = *(undefined1 *)((long)puVar73 + 0x2d);
        uVar25 = puVar73[0x17];
        uVar112 = *(undefined1 *)((long)puVar73 + 0x2f);
        puVar73 = (ushort *)(puVar73 + 0x18);
        uVar78 = uVar78 - 0x10;
        *puVar61 = (char)uVar151;
        puVar61[1] = uVar90;
        puVar61[2] = (char)uVar27;
        puVar61[3] = 0xff;
        puVar61[4] = uVar82;
        puVar61[5] = (char)uVar26;
        puVar61[6] = uVar105;
        puVar61[7] = 0xff;
        puVar61[8] = (char)uVar5;
        puVar61[9] = uVar95;
        puVar61[10] = (char)uVar6;
        puVar61[0xb] = 0xff;
        puVar61[0xc] = uVar83;
        puVar61[0xd] = (char)uVar7;
        puVar61[0xe] = uVar106;
        puVar61[0xf] = 0xff;
        puVar61[0x10] = (char)uVar8;
        puVar61[0x11] = uVar96;
        puVar61[0x12] = (char)uVar9;
        puVar61[0x13] = 0xff;
        puVar61[0x14] = uVar84;
        puVar61[0x15] = (char)uVar10;
        puVar61[0x16] = uVar107;
        puVar61[0x17] = 0xff;
        puVar61[0x18] = (char)uVar11;
        puVar61[0x19] = uVar97;
        puVar61[0x1a] = (char)uVar12;
        puVar61[0x1b] = 0xff;
        puVar61[0x1c] = uVar85;
        puVar61[0x1d] = (char)uVar13;
        puVar61[0x1e] = uVar108;
        puVar61[0x1f] = 0xff;
        puVar61[0x20] = (char)uVar14;
        puVar61[0x21] = uVar98;
        puVar61[0x22] = (char)uVar15;
        puVar61[0x23] = 0xff;
        puVar61[0x24] = uVar86;
        puVar61[0x25] = (char)uVar16;
        puVar61[0x26] = uVar109;
        puVar61[0x27] = 0xff;
        puVar61[0x28] = (char)uVar17;
        puVar61[0x29] = uVar102;
        puVar61[0x2a] = (char)uVar18;
        puVar61[0x2b] = 0xff;
        puVar61[0x2c] = uVar87;
        puVar61[0x2d] = (char)uVar19;
        puVar61[0x2e] = uVar110;
        puVar61[0x2f] = 0xff;
        puVar61[0x30] = (char)uVar20;
        puVar61[0x31] = uVar103;
        puVar61[0x32] = (char)uVar21;
        puVar61[0x33] = 0xff;
        puVar61[0x34] = uVar88;
        puVar61[0x35] = (char)uVar22;
        puVar61[0x36] = uVar111;
        puVar61[0x37] = 0xff;
        puVar61[0x38] = (char)uVar23;
        puVar61[0x39] = uVar104;
        puVar61[0x3a] = (char)uVar24;
        puVar61[0x3b] = 0xff;
        puVar61[0x3c] = uVar89;
        puVar61[0x3d] = (char)uVar25;
        puVar61[0x3e] = uVar112;
        puVar61[0x3f] = 0xff;
        puVar61 = (undefined1 *)(puVar61 + 0x40);
      } while (uVar78 != 0);
      if (uVar1 == uVar80) {
        return 2;
      }
    }
    do {
      puVar61 = (undefined1 *)((long)param_1 + lVar76);
      lVar76 = lVar76 + 3;
      *puVar52 = *puVar61;
      puVar52[1] = puVar61[1];
      uVar82 = puVar61[2];
      puVar52[3] = 0xff;
      puVar52[2] = uVar82;
      puVar52 = (undefined1 *)(puVar52 + 4);
    } while (lVar76 < (long)(param_2 - 2));
  }
  return 2;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_convertRGB888ToFormat(0x783854UL, (void *)static_cast<undefined8 (*)(ushort *, size_t, undefined4, undefined8 *, size_t *)>(&cocos2d_Texture2D_convertRGB888ToFormat));
