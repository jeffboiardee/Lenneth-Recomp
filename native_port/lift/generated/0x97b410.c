#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row_paeth4_neon @ 0x97b410

void png_read_filter_row_paeth4_neon(long param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  lift_vreg auVar3;
  lift_vreg auVar4;
  lift_vreg auVar5;
  lift_vreg auVar6;
  lift_vreg auVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  ushort uVar16;
  undefined4 uVar17;
  ushort uVar19;
  undefined4 uVar18;
  byte bVar20;
  ushort uVar21;
  byte bVar25;
  undefined4 uVar22;
  byte bVar24;
  byte bVar27;
  undefined4 uVar23;
  ushort uVar26;
  ushort uVar28;
  ushort uVar29;
  ushort uVar30;
  ushort uVar31;
  byte bVar32;
  byte bVar33;
  byte bVar34;
  byte bVar35;
  byte bVar36;
  byte bVar37;
  byte bVar38;
  byte bVar39;
  byte bVar40;
  ushort uVar41;
  byte bVar46;
  undefined4 uVar42;
  undefined4 uVar43;
  byte bVar45;
  ushort uVar47;
  byte bVar48;
  byte bVar49;
  byte bVar50;
  ushort uVar51;
  byte bVar56;
  undefined4 uVar52;
  byte bVar54;
  byte bVar59;
  undefined4 uVar53;
  byte bVar55;
  byte bVar57;
  ushort uVar58;
  byte bVar60;
  ulong uVar44;
  ushort uVar61;
  ushort uVar62;
  ushort uVar63;
  ushort uVar64;
  byte bVar65;
  byte bVar71;
  byte bVar72;
  undefined4 uVar66;
  byte bVar73;
  undefined4 uVar67;
  byte bVar74;
  byte bVar77;
  byte bVar78;
  undefined4 uVar75;
  byte bVar79;
  undefined4 uVar76;
  lift_vreg auVar68;
  lift_vreg auVar69;
  lift_vreg auVar70;
  byte bVar80;
  byte bVar81;
  byte bVar82;
  byte bVar83;
  byte bVar84;
  byte bVar86;
  ushort uVar85;
  byte bVar87;
  byte bVar89;
  ushort uVar88;
  ushort uVar90;
  ushort uVar91;
  ushort uVar92;
  ushort uVar93;
  ushort uVar94;
  ushort uVar95;
  ushort uVar96;
  ushort uVar97;
  ushort uVar98;
  ushort uVar99;
  ushort uVar100;
  ushort uVar101;
  ushort uVar102;
  ushort uVar103;
  undefined4 local_8;
  
  puVar2 = (undefined4 *)((long)param_2 + *(long *)(param_1 + 8));
  if (param_2 < (void *)puVar2) {
    bVar8 = 0;
    bVar9 = 0;
    bVar10 = 0;
    bVar11 = 0;
    bVar12 = 0;
    bVar13 = 0;
    bVar14 = 0;
    bVar15 = 0;
    bVar40 = 0;
    bVar45 = 0;
    bVar46 = 0;
    bVar48 = 0;
    bVar50 = 0;
    bVar55 = 0;
    bVar57 = 0;
    bVar60 = 0;
    do {
      uVar17 = *param_3;
      uVar18 = param_3[1];
      uVar42 = param_3[2];
      uVar66 = param_3[3];
      uVar22 = param_3[4];
      uVar52 = param_3[5];
      bVar36 = (byte)uVar52;
      bVar37 = (byte)((uint)uVar52 >> 8);
      bVar38 = (byte)((uint)uVar52 >> 0x10);
      bVar39 = (byte)((uint)uVar52 >> 0x18);
      uVar52 = param_3[6];
      uVar75 = param_3[7];
      uVar96 = (decltype(uVar96))MP_INT_ABS((ushort)bVar8 - (ushort)bVar40);
      uVar97 = (decltype(uVar97))MP_INT_ABS((ushort)bVar9 - (ushort)bVar45);
      uVar98 = (decltype(uVar98))MP_INT_ABS((ushort)bVar10 - (ushort)bVar46);
      uVar99 = (decltype(uVar99))MP_INT_ABS((ushort)bVar11 - (ushort)bVar48);
      uVar100 = (decltype(uVar100))MP_INT_ABS((ushort)bVar12 - (ushort)bVar50);
      uVar101 = (decltype(uVar101))MP_INT_ABS((ushort)bVar13 - (ushort)bVar55);
      uVar102 = (decltype(uVar102))MP_INT_ABS((ushort)bVar14 - (ushort)bVar57);
      uVar103 = (decltype(uVar103))MP_INT_ABS((ushort)bVar15 - (ushort)bVar60);
      bVar32 = (byte)uVar17;
      bVar33 = (byte)((uint)uVar17 >> 8);
      bVar34 = (byte)((uint)uVar17 >> 0x10);
      bVar35 = (byte)((uint)uVar17 >> 0x18);
      bVar20 = (byte)uVar22;
      bVar24 = (byte)((uint)uVar22 >> 8);
      bVar25 = (byte)((uint)uVar22 >> 0x10);
      bVar27 = (byte)((uint)uVar22 >> 0x18);
      bVar49 = (byte)uVar52;
      bVar54 = (byte)((uint)uVar52 >> 8);
      bVar56 = (byte)((uint)uVar52 >> 0x10);
      bVar59 = (byte)((uint)uVar52 >> 0x18);
      bVar65 = (byte)uVar66;
      bVar71 = (byte)((uint)uVar66 >> 8);
      bVar72 = (byte)((uint)uVar66 >> 0x10);
      bVar73 = (byte)((uint)uVar66 >> 0x18);
      bVar74 = (byte)uVar75;
      bVar77 = (byte)((uint)uVar75 >> 8);
      bVar78 = (byte)((uint)uVar75 >> 0x10);
      bVar79 = (byte)((uint)uVar75 >> 0x18);
      param_3 = param_3 + 4;
      uVar75 = *param_2;
      uVar52 = param_2[1];
      uVar43 = param_2[2];
      uVar67 = param_2[3];
      uVar23 = param_2[4];
      uVar22 = param_2[5];
      uVar53 = param_2[6];
      uVar76 = param_2[7];
      puVar1 = (undefined4 *)(param_2 + 4);
      uVar41 = (decltype(uVar41))MP_INT_ABS((ushort)bVar32 - (ushort)bVar40);
      uVar47 = (decltype(uVar47))MP_INT_ABS((ushort)bVar33 - (ushort)bVar45);
      uVar51 = (decltype(uVar51))MP_INT_ABS((ushort)bVar34 - (ushort)bVar46);
      uVar58 = (decltype(uVar58))MP_INT_ABS((ushort)bVar35 - (ushort)bVar48);
      uVar61 = (decltype(uVar61))MP_INT_ABS((ushort)bVar20 - (ushort)bVar50);
      uVar62 = (decltype(uVar62))MP_INT_ABS((ushort)bVar24 - (ushort)bVar55);
      uVar63 = (decltype(uVar63))MP_INT_ABS((ushort)bVar25 - (ushort)bVar57);
      uVar64 = (decltype(uVar64))MP_INT_ABS((ushort)bVar27 - (ushort)bVar60);
      LIFT_LANE(auVar68, 0, 2) = (ushort)bVar8 + (ushort)bVar32;
      LIFT_LANE(auVar68, 2, 2) = (ushort)bVar9 + (ushort)bVar33;
      LIFT_LANE(auVar68, 4, 2) = (ushort)bVar10 + (ushort)bVar34;
      LIFT_LANE(auVar68, 6, 2) = (ushort)bVar11 + (ushort)bVar35;
      LIFT_LANE(auVar68, 8, 2) = (ushort)bVar12 + (ushort)bVar20;
      LIFT_LANE(auVar68, 10, 2) = (ushort)bVar13 + (ushort)bVar24;
      LIFT_LANE(auVar68, 12, 2) = (ushort)bVar14 + (ushort)bVar25;
      LIFT_LANE(auVar68, 14, 2) = (ushort)bVar15 + (ushort)bVar27;
      LIFT_LANE(auVar7, 2, 2) = (ushort)bVar45 + (ushort)bVar45;
      LIFT_LANE(auVar7, 0, 2) = (ushort)bVar40 + (ushort)bVar40;
      LIFT_LANE(auVar7, 4, 2) = (ushort)bVar46 + (ushort)bVar46;
      LIFT_LANE(auVar7, 6, 2) = (ushort)bVar48 + (ushort)bVar48;
      LIFT_LANE(auVar7, 8, 2) = (ushort)bVar50 + (ushort)bVar50;
      LIFT_LANE(auVar7, 10, 2) = (ushort)bVar55 + (ushort)bVar55;
      LIFT_LANE(auVar7, 12, 2) = (ushort)bVar57 + (ushort)bVar57;
      LIFT_LANE(auVar7, 14, 2) = (ushort)bVar60 + (ushort)bVar60;
      auVar69 = NEON_uabd(auVar68,auVar7,2);
      bVar40 = bVar40 ^ (bVar40 ^ bVar32) & -(uVar96 <= LIFT_LANE(auVar69, 0, 2));
      bVar45 = bVar45 ^ (bVar45 ^ bVar33) & -(uVar97 <= LIFT_LANE(auVar69, 2, 2));
      bVar46 = bVar46 ^ (bVar46 ^ bVar34) & -(uVar98 <= LIFT_LANE(auVar69, 4, 2));
      bVar48 = bVar48 ^ (bVar48 ^ bVar35) & -(uVar99 <= LIFT_LANE(auVar69, 6, 2));
      bVar50 = bVar50 ^ (bVar50 ^ bVar20) & -(uVar100 <= LIFT_LANE(auVar69, 8, 2));
      bVar55 = bVar55 ^ (bVar55 ^ bVar24) & -(uVar101 <= LIFT_LANE(auVar69, 10, 2));
      bVar57 = bVar57 ^ (bVar57 ^ bVar25) & -(uVar102 <= LIFT_LANE(auVar69, 12, 2));
      bVar60 = bVar60 ^ (bVar60 ^ bVar27) & -(uVar103 <= LIFT_LANE(auVar69, 14, 2));
      bVar84 = (byte)uVar18;
      bVar86 = (byte)((uint)uVar18 >> 8);
      bVar87 = (byte)((uint)uVar18 >> 0x10);
      bVar89 = (byte)((uint)uVar18 >> 0x18);
      uVar85 = (decltype(uVar85))MP_INT_ABS((ushort)bVar84 - (ushort)bVar32);
      uVar88 = (decltype(uVar88))MP_INT_ABS((ushort)bVar86 - (ushort)bVar33);
      uVar90 = (decltype(uVar90))MP_INT_ABS((ushort)bVar87 - (ushort)bVar34);
      uVar91 = (decltype(uVar91))MP_INT_ABS((ushort)bVar89 - (ushort)bVar35);
      uVar92 = (decltype(uVar92))MP_INT_ABS((ushort)bVar36 - (ushort)bVar20);
      uVar93 = (decltype(uVar93))MP_INT_ABS((ushort)bVar37 - (ushort)bVar24);
      uVar94 = (decltype(uVar94))MP_INT_ABS((ushort)bVar38 - (ushort)bVar25);
      uVar95 = (decltype(uVar95))MP_INT_ABS((ushort)bVar39 - (ushort)bVar27);
      bVar80 = (byte)uVar42;
      bVar81 = (byte)((uint)uVar42 >> 8);
      bVar82 = (byte)((uint)uVar42 >> 0x10);
      bVar83 = (byte)((uint)uVar42 >> 0x18);
      uVar16 = (decltype(uVar16))MP_INT_ABS((ushort)bVar80 - (ushort)bVar84);
      uVar19 = (decltype(uVar19))MP_INT_ABS((ushort)bVar81 - (ushort)bVar86);
      uVar21 = (decltype(uVar21))MP_INT_ABS((ushort)bVar82 - (ushort)bVar87);
      uVar26 = (decltype(uVar26))MP_INT_ABS((ushort)bVar83 - (ushort)bVar89);
      uVar28 = (decltype(uVar28))MP_INT_ABS((ushort)bVar49 - (ushort)bVar36);
      uVar29 = (decltype(uVar29))MP_INT_ABS((ushort)bVar54 - (ushort)bVar37);
      uVar30 = (decltype(uVar30))MP_INT_ABS((ushort)bVar56 - (ushort)bVar38);
      uVar31 = (decltype(uVar31))MP_INT_ABS((ushort)bVar59 - (ushort)bVar39);
      bVar40 = (bVar40 ^ (bVar40 ^ bVar8) & -(uVar41 <= LIFT_LANE(auVar69, 0, 2)) & -(uVar41 <= uVar96)) +
               (char)uVar75;
      bVar45 = (bVar45 ^ (bVar45 ^ bVar9) & -(uVar47 <= LIFT_LANE(auVar69, 2, 2)) & -(uVar47 <= uVar97)) +
               (char)((uint)uVar75 >> 8);
      bVar46 = (bVar46 ^ (bVar46 ^ bVar10) & -(uVar51 <= LIFT_LANE(auVar69, 4, 2)) & -(uVar51 <= uVar98)) +
               (char)((uint)uVar75 >> 0x10);
      bVar48 = (bVar48 ^ (bVar48 ^ bVar11) & -(uVar58 <= LIFT_LANE(auVar69, 6, 2)) & -(uVar58 <= uVar99)) +
               (char)((uint)uVar75 >> 0x18);
      uVar75 = (decltype(uVar75))CONCAT13(bVar48,CONCAT12(bVar46,CONCAT11(bVar45,bVar40)));
      bVar50 = (bVar50 ^ (bVar50 ^ bVar12) & -(uVar61 <= LIFT_LANE(auVar69, 8, 2)) & -(uVar61 <= uVar100)) +
               (char)uVar23;
      bVar55 = (bVar55 ^ (bVar55 ^ bVar13) & -(uVar62 <= LIFT_LANE(auVar69, 10, 2)) & -(uVar62 <= uVar101)) +
               (char)((uint)uVar23 >> 8);
      bVar57 = (bVar57 ^ (bVar57 ^ bVar14) & -(uVar63 <= LIFT_LANE(auVar69, 12, 2)) & -(uVar63 <= uVar102)) +
               (char)((uint)uVar23 >> 0x10);
      bVar60 = (bVar60 ^ (bVar60 ^ bVar15) & -(uVar64 <= LIFT_LANE(auVar69, 14, 2)) & -(uVar64 <= uVar103)) +
               (char)((uint)uVar23 >> 0x18);
      uVar41 = (decltype(uVar41))MP_INT_ABS((ushort)bVar40 - (ushort)bVar32);
      uVar47 = (decltype(uVar47))MP_INT_ABS((ushort)bVar45 - (ushort)bVar33);
      uVar51 = (decltype(uVar51))MP_INT_ABS((ushort)bVar46 - (ushort)bVar34);
      uVar58 = (decltype(uVar58))MP_INT_ABS((ushort)bVar48 - (ushort)bVar35);
      uVar100 = (decltype(uVar100))MP_INT_ABS((ushort)bVar50 - (ushort)bVar20);
      uVar101 = (decltype(uVar101))MP_INT_ABS((ushort)bVar55 - (ushort)bVar24);
      uVar102 = (decltype(uVar102))MP_INT_ABS((ushort)bVar57 - (ushort)bVar25);
      uVar103 = (decltype(uVar103))MP_INT_ABS((ushort)bVar60 - (ushort)bVar27);
      LIFT_LANE(auVar3, 2, 1) = (char)((ushort)bVar45 + (ushort)bVar86);
      LIFT_LANE(auVar3, 0, 2) = (ushort)bVar40 + (ushort)bVar84;
      LIFT_LANE(auVar3, 3, 1) = (char)((ushort)((ushort)bVar45 + (ushort)bVar86) >> 8);
      LIFT_LANE(auVar3, 4, 1) = (char)((ushort)bVar46 + (ushort)bVar87);
      LIFT_LANE(auVar3, 5, 1) = (char)((ushort)((ushort)bVar46 + (ushort)bVar87) >> 8);
      LIFT_LANE(auVar3, 6, 1) = (char)((ushort)bVar48 + (ushort)bVar89);
      LIFT_LANE(auVar3, 7, 1) = (char)((ushort)((ushort)bVar48 + (ushort)bVar89) >> 8);
      LIFT_LANE(auVar3, 8, 1) = (char)((ushort)bVar50 + (ushort)bVar36);
      LIFT_LANE(auVar3, 9, 1) = (char)((ushort)((ushort)bVar50 + (ushort)bVar36) >> 8);
      LIFT_LANE(auVar3, 10, 1) = (char)((ushort)bVar55 + (ushort)bVar37);
      LIFT_LANE(auVar3, 0xb, 1) = (char)((ushort)((ushort)bVar55 + (ushort)bVar37) >> 8);
      LIFT_LANE(auVar3, 0xc, 1) = (char)((ushort)bVar57 + (ushort)bVar38);
      LIFT_LANE(auVar3, 0xd, 1) = (char)((ushort)((ushort)bVar57 + (ushort)bVar38) >> 8);
      LIFT_LANE(auVar3, 0xe, 1) = (char)((ushort)bVar60 + (ushort)bVar39);
      LIFT_LANE(auVar3, 0xf, 1) = (char)((ushort)((ushort)bVar60 + (ushort)bVar39) >> 8);
      LIFT_LANE(auVar5, 2, 2) = (ushort)bVar33 + (ushort)bVar33;
      LIFT_LANE(auVar5, 0, 2) = (ushort)bVar32 + (ushort)bVar32;
      LIFT_LANE(auVar5, 4, 2) = (ushort)bVar34 + (ushort)bVar34;
      LIFT_LANE(auVar5, 6, 2) = (ushort)bVar35 + (ushort)bVar35;
      LIFT_LANE(auVar5, 8, 2) = (ushort)bVar20 + (ushort)bVar20;
      LIFT_LANE(auVar5, 10, 2) = (ushort)bVar24 + (ushort)bVar24;
      LIFT_LANE(auVar5, 12, 2) = (ushort)bVar25 + (ushort)bVar25;
      LIFT_LANE(auVar5, 14, 2) = (ushort)bVar27 + (ushort)bVar27;
      auVar69 = NEON_uabd(auVar3,auVar5,2);
      uVar44 = (decltype(uVar44))CONCAT17(bVar27,CONCAT16(bVar25,CONCAT15(bVar24,CONCAT14(bVar20,uVar17))));
      uVar44 = uVar44 ^ (uVar44 ^ CONCAT17(bVar39,CONCAT16(bVar38,CONCAT15(bVar37,CONCAT14(bVar36,
                                                  uVar18))))) &
                        CONCAT17(-(uVar103 <= LIFT_LANE(auVar69, 14, 2)),
                                 CONCAT16(-(uVar102 <= LIFT_LANE(auVar69, 12, 2)),
                                          CONCAT15(-(uVar101 <= LIFT_LANE(auVar69, 10, 2)),
                                                   CONCAT14(-(uVar100 <= LIFT_LANE(auVar69, 8, 2)),
                                                            CONCAT13(-(uVar58 <= LIFT_LANE(auVar69, 6, 2)),
                                                                     CONCAT12(-(uVar51 <=
                                                                               LIFT_LANE(auVar69, 4, 2)),
                                                                              CONCAT11(-(uVar47 <=
                                                                                        LIFT_LANE(auVar69, 2, 2)),-(uVar41 <= LIFT_LANE(auVar69, 0, 2)))))))));
      uVar61 = (decltype(uVar61))MP_INT_ABS((ushort)bVar65 - (ushort)bVar80);
      uVar62 = (decltype(uVar62))MP_INT_ABS((ushort)bVar71 - (ushort)bVar81);
      uVar63 = (decltype(uVar63))MP_INT_ABS((ushort)bVar72 - (ushort)bVar82);
      uVar64 = (decltype(uVar64))MP_INT_ABS((ushort)bVar73 - (ushort)bVar83);
      uVar96 = (decltype(uVar96))MP_INT_ABS((ushort)bVar74 - (ushort)bVar49);
      uVar97 = (decltype(uVar97))MP_INT_ABS((ushort)bVar77 - (ushort)bVar54);
      uVar98 = (decltype(uVar98))MP_INT_ABS((ushort)bVar78 - (ushort)bVar56);
      uVar99 = (decltype(uVar99))MP_INT_ABS((ushort)bVar79 - (ushort)bVar59);
      uVar44 = uVar44 ^ (uVar44 ^ CONCAT17(bVar60,CONCAT16(bVar57,CONCAT15(bVar55,CONCAT14(bVar50,
                                                  uVar75))))) &
                        CONCAT17(-(uVar95 <= LIFT_LANE(auVar69, 14, 2)) & -(uVar95 <= uVar103),
                                 CONCAT16(-(uVar94 <= LIFT_LANE(auVar69, 12, 2)) & -(uVar94 <= uVar102),
                                          CONCAT15(-(uVar93 <= LIFT_LANE(auVar69, 10, 2)) &
                                                   -(uVar93 <= uVar101),
                                                   CONCAT14(-(uVar92 <= LIFT_LANE(auVar69, 8, 2)) &
                                                            -(uVar92 <= uVar100),
                                                            CONCAT13(-(uVar91 <= LIFT_LANE(auVar69, 6, 2)) &
                                                                     -(uVar91 <= uVar58),
                                                                     CONCAT12(-(uVar90 <=
                                                                               LIFT_LANE(auVar69, 4, 2)) &
                                                                              -(uVar90 <= uVar51),
                                                                              CONCAT11(-(uVar88 <=
                                                                                        LIFT_LANE(auVar69, 2, 2)) & -(uVar88 <= uVar47),
                                                  -(uVar85 <= LIFT_LANE(auVar69, 0, 2)) & -(uVar85 <= uVar41)))
                                                  )))));
      bVar32 = (char)uVar44 + (char)uVar52;
      bVar33 = (char)(uVar44 >> 8) + (char)((uint)uVar52 >> 8);
      bVar34 = (char)(uVar44 >> 0x10) + (char)((uint)uVar52 >> 0x10);
      bVar35 = (char)(uVar44 >> 0x18) + (char)((uint)uVar52 >> 0x18);
      bVar40 = (char)(uVar44 >> 0x20) + (char)uVar22;
      bVar45 = (char)(uVar44 >> 0x28) + (char)((uint)uVar22 >> 8);
      bVar46 = (char)(uVar44 >> 0x30) + (char)((uint)uVar22 >> 0x10);
      bVar48 = (char)(uVar44 >> 0x38) + (char)((uint)uVar22 >> 0x18);
      uVar85 = (decltype(uVar85))MP_INT_ABS((ushort)bVar32 - (ushort)bVar84);
      uVar88 = (decltype(uVar88))MP_INT_ABS((ushort)bVar33 - (ushort)bVar86);
      uVar90 = (decltype(uVar90))MP_INT_ABS((ushort)bVar34 - (ushort)bVar87);
      uVar91 = (decltype(uVar91))MP_INT_ABS((ushort)bVar35 - (ushort)bVar89);
      uVar92 = (decltype(uVar92))MP_INT_ABS((ushort)bVar40 - (ushort)bVar36);
      uVar93 = (decltype(uVar93))MP_INT_ABS((ushort)bVar45 - (ushort)bVar37);
      uVar94 = (decltype(uVar94))MP_INT_ABS((ushort)bVar46 - (ushort)bVar38);
      uVar95 = (decltype(uVar95))MP_INT_ABS((ushort)bVar48 - (ushort)bVar39);
      LIFT_LANE(auVar70, 0, 2) = (ushort)bVar32 + (ushort)bVar80;
      LIFT_LANE(auVar70, 2, 2) = (ushort)bVar33 + (ushort)bVar81;
      LIFT_LANE(auVar70, 4, 2) = (ushort)bVar34 + (ushort)bVar82;
      LIFT_LANE(auVar70, 6, 2) = (ushort)bVar35 + (ushort)bVar83;
      LIFT_LANE(auVar70, 8, 2) = (ushort)bVar40 + (ushort)bVar49;
      LIFT_LANE(auVar70, 10, 2) = (ushort)bVar45 + (ushort)bVar54;
      LIFT_LANE(auVar70, 12, 2) = (ushort)bVar46 + (ushort)bVar56;
      LIFT_LANE(auVar70, 14, 2) = (ushort)bVar48 + (ushort)bVar59;
      LIFT_LANE(auVar6, 2, 2) = (ushort)bVar86 + (ushort)bVar86;
      LIFT_LANE(auVar6, 0, 2) = (ushort)bVar84 + (ushort)bVar84;
      LIFT_LANE(auVar6, 4, 2) = (ushort)bVar87 + (ushort)bVar87;
      LIFT_LANE(auVar6, 6, 2) = (ushort)bVar89 + (ushort)bVar89;
      LIFT_LANE(auVar6, 8, 2) = (ushort)bVar36 + (ushort)bVar36;
      LIFT_LANE(auVar6, 10, 2) = (ushort)bVar37 + (ushort)bVar37;
      LIFT_LANE(auVar6, 12, 2) = (ushort)bVar38 + (ushort)bVar38;
      LIFT_LANE(auVar6, 14, 2) = (ushort)bVar39 + (ushort)bVar39;
      auVar69 = NEON_uabd(auVar70,auVar6,2);
      uVar44 = (decltype(uVar44))CONCAT17(bVar39,CONCAT16(bVar38,CONCAT15(bVar37,CONCAT14(bVar36,uVar18))));
      uVar44 = uVar44 ^ (uVar44 ^ CONCAT17(bVar59,CONCAT16(bVar56,CONCAT15(bVar54,CONCAT14(bVar49,
                                                  uVar42))))) &
                        CONCAT17(-(uVar95 <= LIFT_LANE(auVar69, 14, 2)),
                                 CONCAT16(-(uVar94 <= LIFT_LANE(auVar69, 12, 2)),
                                          CONCAT15(-(uVar93 <= LIFT_LANE(auVar69, 10, 2)),
                                                   CONCAT14(-(uVar92 <= LIFT_LANE(auVar69, 8, 2)),
                                                            CONCAT13(-(uVar91 <= LIFT_LANE(auVar69, 6, 2)),
                                                                     CONCAT12(-(uVar90 <=
                                                                               LIFT_LANE(auVar69, 4, 2)),
                                                                              CONCAT11(-(uVar88 <=
                                                                                        LIFT_LANE(auVar69, 2, 2)),-(uVar85 <= LIFT_LANE(auVar69, 0, 2)))))))));
      uVar44 = uVar44 ^ (uVar44 ^ CONCAT17(bVar48,CONCAT16(bVar46,CONCAT15(bVar45,CONCAT14(bVar40,
                                                  CONCAT13(bVar35,CONCAT12(bVar34,CONCAT11(bVar33,
                                                  bVar32)))))))) &
                        CONCAT17(-(uVar31 <= LIFT_LANE(auVar69, 14, 2)) & -(uVar31 <= uVar95),
                                 CONCAT16(-(uVar30 <= LIFT_LANE(auVar69, 12, 2)) & -(uVar30 <= uVar94),
                                          CONCAT15(-(uVar29 <= LIFT_LANE(auVar69, 10, 2)) & -(uVar29 <= uVar93)
                                                   ,CONCAT14(-(uVar28 <= LIFT_LANE(auVar69, 8, 2)) &
                                                             -(uVar28 <= uVar92),
                                                             CONCAT13(-(uVar26 <= LIFT_LANE(auVar69, 6, 2)) &
                                                                      -(uVar26 <= uVar91),
                                                                      CONCAT12(-(uVar21 <=
                                                                                LIFT_LANE(auVar69, 4, 2)) &
                                                                               -(uVar21 <= uVar90),
                                                                               CONCAT11(-(uVar19 <=
                                                                                         LIFT_LANE(auVar69, 2, 2)) & -(uVar19 <= uVar88),
                                                  -(uVar16 <= LIFT_LANE(auVar69, 0, 2)) & -(uVar16 <= uVar85)))
                                                  )))));
      bVar40 = (char)uVar44 + (char)uVar43;
      bVar45 = (char)(uVar44 >> 8) + (char)((uint)uVar43 >> 8);
      bVar46 = (char)(uVar44 >> 0x10) + (char)((uint)uVar43 >> 0x10);
      bVar48 = (char)(uVar44 >> 0x18) + (char)((uint)uVar43 >> 0x18);
      uVar18 = (decltype(uVar18))CONCAT13(bVar48,CONCAT12(bVar46,CONCAT11(bVar45,bVar40)));
      bVar50 = (char)(uVar44 >> 0x20) + (char)uVar53;
      bVar55 = (char)(uVar44 >> 0x28) + (char)((uint)uVar53 >> 8);
      bVar57 = (char)(uVar44 >> 0x30) + (char)((uint)uVar53 >> 0x10);
      bVar60 = (char)(uVar44 >> 0x38) + (char)((uint)uVar53 >> 0x18);
      uVar85 = (decltype(uVar85))MP_INT_ABS((ushort)bVar40 - (ushort)bVar80);
      uVar88 = (decltype(uVar88))MP_INT_ABS((ushort)bVar45 - (ushort)bVar81);
      uVar90 = (decltype(uVar90))MP_INT_ABS((ushort)bVar46 - (ushort)bVar82);
      uVar91 = (decltype(uVar91))MP_INT_ABS((ushort)bVar48 - (ushort)bVar83);
      uVar92 = (decltype(uVar92))MP_INT_ABS((ushort)bVar50 - (ushort)bVar49);
      uVar93 = (decltype(uVar93))MP_INT_ABS((ushort)bVar55 - (ushort)bVar54);
      uVar94 = (decltype(uVar94))MP_INT_ABS((ushort)bVar57 - (ushort)bVar56);
      uVar95 = (decltype(uVar95))MP_INT_ABS((ushort)bVar60 - (ushort)bVar59);
      LIFT_LANE(auVar69, 2, 1) = (char)((ushort)bVar45 + (ushort)bVar71);
      LIFT_LANE(auVar69, 0, 2) = (ushort)bVar40 + (ushort)bVar65;
      LIFT_LANE(auVar69, 3, 1) = (char)((ushort)((ushort)bVar45 + (ushort)bVar71) >> 8);
      LIFT_LANE(auVar69, 4, 1) = (char)((ushort)bVar46 + (ushort)bVar72);
      LIFT_LANE(auVar69, 5, 1) = (char)((ushort)((ushort)bVar46 + (ushort)bVar72) >> 8);
      LIFT_LANE(auVar69, 6, 1) = (char)((ushort)bVar48 + (ushort)bVar73);
      LIFT_LANE(auVar69, 7, 1) = (char)((ushort)((ushort)bVar48 + (ushort)bVar73) >> 8);
      LIFT_LANE(auVar69, 8, 1) = (char)((ushort)bVar50 + (ushort)bVar74);
      LIFT_LANE(auVar69, 9, 1) = (char)((ushort)((ushort)bVar50 + (ushort)bVar74) >> 8);
      LIFT_LANE(auVar69, 10, 1) = (char)((ushort)bVar55 + (ushort)bVar77);
      LIFT_LANE(auVar69, 0xb, 1) = (char)((ushort)((ushort)bVar55 + (ushort)bVar77) >> 8);
      LIFT_LANE(auVar69, 0xc, 1) = (char)((ushort)bVar57 + (ushort)bVar78);
      LIFT_LANE(auVar69, 0xd, 1) = (char)((ushort)((ushort)bVar57 + (ushort)bVar78) >> 8);
      LIFT_LANE(auVar69, 0xe, 1) = (char)((ushort)bVar60 + (ushort)bVar79);
      LIFT_LANE(auVar69, 0xf, 1) = (char)((ushort)((ushort)bVar60 + (ushort)bVar79) >> 8);
      LIFT_LANE(auVar4, 2, 1) = (char)((ushort)bVar81 + (ushort)bVar81);
      LIFT_LANE(auVar4, 0, 2) = (ushort)bVar80 + (ushort)bVar80;
      LIFT_LANE(auVar4, 3, 1) = (char)((ushort)((ushort)bVar81 + (ushort)bVar81) >> 8);
      LIFT_LANE(auVar4, 4, 1) = (char)((ushort)bVar82 + (ushort)bVar82);
      LIFT_LANE(auVar4, 5, 1) = (char)((ushort)((ushort)bVar82 + (ushort)bVar82) >> 8);
      LIFT_LANE(auVar4, 6, 1) = (char)((ushort)bVar83 + (ushort)bVar83);
      LIFT_LANE(auVar4, 7, 1) = (char)((ushort)((ushort)bVar83 + (ushort)bVar83) >> 8);
      LIFT_LANE(auVar4, 8, 2) = (ushort)bVar49 + (ushort)bVar49;
      LIFT_LANE(auVar4, 10, 2) = (ushort)bVar54 + (ushort)bVar54;
      LIFT_LANE(auVar4, 12, 2) = (ushort)bVar56 + (ushort)bVar56;
      LIFT_LANE(auVar4, 14, 2) = (ushort)bVar59 + (ushort)bVar59;
      auVar69 = NEON_uabd(auVar69,auVar4,2);
      uVar44 = (decltype(uVar44))CONCAT17(bVar59,CONCAT16(bVar56,CONCAT15(bVar54,CONCAT14(bVar49,uVar42))));
      uVar44 = uVar44 ^ (uVar44 ^ CONCAT17(bVar79,CONCAT16(bVar78,CONCAT15(bVar77,CONCAT14(bVar74,
                                                  uVar66))))) &
                        CONCAT17(-(uVar95 <= LIFT_LANE(auVar69, 14, 2)),
                                 CONCAT16(-(uVar94 <= LIFT_LANE(auVar69, 12, 2)),
                                          CONCAT15(-(uVar93 <= LIFT_LANE(auVar69, 10, 2)),
                                                   CONCAT14(-(uVar92 <= LIFT_LANE(auVar69, 8, 2)),
                                                            CONCAT13(-(uVar91 <= LIFT_LANE(auVar69, 6, 2)),
                                                                     CONCAT12(-(uVar90 <=
                                                                               LIFT_LANE(auVar69, 4, 2)),
                                                                              CONCAT11(-(uVar88 <=
                                                                                        LIFT_LANE(auVar69, 2, 2)),-(uVar85 <= LIFT_LANE(auVar69, 0, 2)))))))));
      uVar44 = uVar44 ^ (uVar44 ^ CONCAT17(bVar60,CONCAT16(bVar57,CONCAT15(bVar55,CONCAT14(bVar50,
                                                  uVar18))))) &
                        CONCAT17(-(uVar99 <= LIFT_LANE(auVar69, 14, 2) && uVar99 <= uVar95),
                                 CONCAT16(-(uVar98 <= LIFT_LANE(auVar69, 12, 2) && uVar98 <= uVar94),
                                          CONCAT15(-(uVar97 <= LIFT_LANE(auVar69, 10, 2) && uVar97 <= uVar93),
                                                   CONCAT14(-(uVar96 <= LIFT_LANE(auVar69, 8, 2) &&
                                                             uVar96 <= uVar92),
                                                            CONCAT13(-(uVar64 <= LIFT_LANE(auVar69, 6, 2) &&
                                                                      uVar64 <= uVar91),
                                                                     CONCAT12(-(uVar63 <=
                                                                               LIFT_LANE(auVar69, 4, 2)) &
                                                                              -(uVar63 <= uVar90),
                                                                              CONCAT11(-(uVar62 <=
                                                                                        LIFT_LANE(auVar69, 2, 2)) & -(uVar62 <= uVar88),
                                                  -(uVar61 <= LIFT_LANE(auVar69, 0, 2)) & -(uVar61 <= uVar85)))
                                                  )))));
      bVar8 = (char)uVar44 + (char)uVar67;
      bVar9 = (char)(uVar44 >> 8) + (char)((uint)uVar67 >> 8);
      bVar10 = (char)(uVar44 >> 0x10) + (char)((uint)uVar67 >> 0x10);
      bVar11 = (char)(uVar44 >> 0x18) + (char)((uint)uVar67 >> 0x18);
      bVar12 = (char)(uVar44 >> 0x20) + (char)uVar76;
      bVar13 = (char)(uVar44 >> 0x28) + (char)((uint)uVar76 >> 8);
      bVar14 = (char)(uVar44 >> 0x30) + (char)((uint)uVar76 >> 0x10);
      bVar15 = (char)(uVar44 >> 0x38) + (char)((uint)uVar76 >> 0x18);
      local_8 = CONCAT13(bVar11,CONCAT12(bVar10,CONCAT11(bVar9,bVar8)));
      *param_2 = uVar75;
      param_2[1] = CONCAT13(bVar35,CONCAT12(bVar34,CONCAT11(bVar33,bVar32)));
      param_2[2] = uVar18;
      param_2[3] = local_8;
      param_2 = puVar1;
      bVar40 = bVar65;
      bVar45 = bVar71;
      bVar46 = bVar72;
      bVar48 = bVar73;
      bVar50 = bVar74;
      bVar55 = bVar77;
      bVar57 = bVar78;
      bVar60 = bVar79;
    } while ((void *)puVar1 < (void *)puVar2);
  }
  return;
}


static lift_fn_register lift_reg_png_read_filter_row_paeth4_neon(0x87b410UL, (void *)static_cast<void (*)(long, undefined4 *, undefined4 *)>(&png_read_filter_row_paeth4_neon));
