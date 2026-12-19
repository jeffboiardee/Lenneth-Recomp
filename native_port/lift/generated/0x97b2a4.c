#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row_paeth3_neon @ 0x97b2a4

void png_read_filter_row_paeth3_neon(long param_1,undefined8 *param_2,ulong *param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  lift_vreg auVar4;
  lift_vreg auVar5;
  lift_vreg auVar6;
  ulong uVar7;
  byte bVar8;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  undefined4 uVar9;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  byte bVar16;
  ushort uVar17;
  ushort uVar21;
  ushort uVar22;
  ushort uVar23;
  ulong uVar18;
  ulong uVar19;
  ushort uVar24;
  ushort uVar25;
  ushort uVar26;
  ushort uVar27;
  lift_vreg auVar20;
  byte bVar29;
  byte bVar30;
  byte bVar31;
  ulong uVar28;
  byte bVar32;
  lift_vreg auVar33;
  ushort uVar34;
  ushort uVar35;
  ushort uVar39;
  undefined4 uVar36;
  ushort uVar38;
  byte bVar40;
  ushort uVar41;
  ushort uVar42;
  byte bVar43;
  byte bVar44;
  ushort uVar45;
  ulong uVar37;
  ushort uVar46;
  byte bVar47;
  ushort uVar48;
  ushort uVar49;
  ushort uVar50;
  ushort uVar51;
  ushort uVar52;
  ushort uVar53;
  ushort uVar54;
  ushort uVar55;
  byte bVar56;
  byte bVar57;
  byte bVar58;
  byte bVar59;
  undefined8 uVar60;
  lift_vreg auVar61;
  lift_vreg auVar62;
  lift_vreg auVar63;
  lift_vreg auVar64;
  byte bVar65;
  byte bVar66;
  byte bVar67;
  byte bVar68;
  byte bVar69;
  byte bVar70;
  byte bVar71;
  ulong uVar72;
  undefined8 uVar73;
  undefined8 uVar74;
  undefined8 uVar75;
  
  uVar75 = *param_2;
  puVar3 = (undefined8 *)((long)param_2 + *(long *)(param_1 + 8));
  if (param_2 < (void *)puVar3) {
    uVar18 = 0;
    auVar64 = ZEXT816(0);
    uVar73 = param_2[1];
    do {
      uVar7 = *param_3;
      bVar29 = (byte)uVar7;
      bVar30 = (byte)(uVar7 >> 8);
      bVar31 = (byte)(uVar7 >> 0x10);
      bVar32 = (byte)(uVar7 >> 0x18);
      bVar56 = (byte)(uVar7 >> 0x20);
      bVar57 = (byte)(uVar7 >> 0x28);
      bVar58 = (byte)(uVar7 >> 0x30);
      bVar59 = (byte)(uVar7 >> 0x38);
      bVar8 = (byte)uVar18;
      bVar10 = (byte)(uVar18 >> 8);
      bVar11 = (byte)(uVar18 >> 0x10);
      bVar12 = (byte)(uVar18 >> 0x18);
      bVar13 = (byte)(uVar18 >> 0x20);
      bVar14 = (byte)(uVar18 >> 0x28);
      bVar15 = (byte)(uVar18 >> 0x30);
      bVar16 = (byte)(uVar18 >> 0x38);
      uVar34 = (decltype(uVar34))MP_INT_ABS((ushort)LIFT_LANE(auVar64, 0, 1) - (ushort)bVar8);
      uVar38 = (decltype(uVar38))MP_INT_ABS((ushort)LIFT_LANE(auVar64, 1, 1) - (ushort)bVar10);
      uVar41 = (decltype(uVar41))MP_INT_ABS((ushort)LIFT_LANE(auVar64, 2, 1) - (ushort)bVar11);
      uVar45 = (decltype(uVar45))MP_INT_ABS((ushort)LIFT_LANE(auVar64, 3, 1) - (ushort)bVar12);
      uVar48 = (decltype(uVar48))MP_INT_ABS((ushort)LIFT_LANE(auVar64, 4, 1) - (ushort)bVar13);
      uVar50 = (decltype(uVar50))MP_INT_ABS((ushort)LIFT_LANE(auVar64, 5, 1) - (ushort)bVar14);
      uVar52 = (decltype(uVar52))MP_INT_ABS((ushort)LIFT_LANE(auVar64, 6, 1) - (ushort)bVar15);
      uVar54 = (decltype(uVar54))MP_INT_ABS((ushort)LIFT_LANE(auVar64, 7, 1) - (ushort)bVar16);
      uVar17 = (decltype(uVar17))MP_INT_ABS((ushort)bVar29 - (ushort)bVar8);
      uVar21 = (decltype(uVar21))MP_INT_ABS((ushort)bVar30 - (ushort)bVar10);
      uVar22 = (decltype(uVar22))MP_INT_ABS((ushort)bVar31 - (ushort)bVar11);
      uVar23 = (decltype(uVar23))MP_INT_ABS((ushort)bVar32 - (ushort)bVar12);
      uVar24 = (decltype(uVar24))MP_INT_ABS((ushort)bVar56 - (ushort)bVar13);
      uVar25 = (decltype(uVar25))MP_INT_ABS((ushort)bVar57 - (ushort)bVar14);
      uVar26 = (decltype(uVar26))MP_INT_ABS((ushort)bVar58 - (ushort)bVar15);
      uVar27 = (decltype(uVar27))MP_INT_ABS((ushort)bVar59 - (ushort)bVar16);
      LIFT_LANE(auVar61, 0, 2) = (ushort)LIFT_LANE(auVar64, 0, 1) + (ushort)bVar29;
      LIFT_LANE(auVar61, 2, 2) = (ushort)LIFT_LANE(auVar64, 1, 1) + (ushort)bVar30;
      LIFT_LANE(auVar61, 4, 2) = (ushort)LIFT_LANE(auVar64, 2, 1) + (ushort)bVar31;
      LIFT_LANE(auVar61, 6, 2) = (ushort)LIFT_LANE(auVar64, 3, 1) + (ushort)bVar32;
      LIFT_LANE(auVar61, 8, 2) = (ushort)LIFT_LANE(auVar64, 4, 1) + (ushort)bVar56;
      LIFT_LANE(auVar61, 10, 2) = (ushort)LIFT_LANE(auVar64, 5, 1) + (ushort)bVar57;
      LIFT_LANE(auVar61, 12, 2) = (ushort)LIFT_LANE(auVar64, 6, 1) + (ushort)bVar58;
      LIFT_LANE(auVar61, 14, 2) = (ushort)LIFT_LANE(auVar64, 7, 1) + (ushort)bVar59;
      puVar2 = (undefined8 *)((long)param_2 + 0xc);
      LIFT_LANE(auVar62, 2, 1) = (char)((ushort)bVar10 + (ushort)bVar10);
      LIFT_LANE(auVar62, 0, 2) = (ushort)bVar8 + (ushort)bVar8;
      LIFT_LANE(auVar62, 3, 1) = (char)((ushort)((ushort)bVar10 + (ushort)bVar10) >> 8);
      LIFT_LANE(auVar62, 4, 1) = (char)((ushort)bVar11 + (ushort)bVar11);
      LIFT_LANE(auVar62, 5, 1) = (char)((ushort)((ushort)bVar11 + (ushort)bVar11) >> 8);
      LIFT_LANE(auVar62, 6, 1) = (char)((ushort)bVar12 + (ushort)bVar12);
      LIFT_LANE(auVar62, 7, 1) = (char)((ushort)((ushort)bVar12 + (ushort)bVar12) >> 8);
      LIFT_LANE(auVar62, 8, 2) = (ushort)bVar13 + (ushort)bVar13;
      LIFT_LANE(auVar62, 10, 2) = (ushort)bVar14 + (ushort)bVar14;
      LIFT_LANE(auVar62, 12, 2) = (ushort)bVar15 + (ushort)bVar15;
      LIFT_LANE(auVar62, 14, 2) = (ushort)bVar16 + (ushort)bVar16;
      auVar62 = NEON_uabd(auVar61,auVar62,2);
      uVar37 = param_3[1];
      uVar72 = (decltype(uVar72))NEON_ext(uVar7,uVar37,3,1);
      uVar18 = uVar18 ^ (uVar18 ^ uVar7) &
                        CONCAT17(-(uVar54 <= LIFT_LANE(auVar62, 14, 2)),
                                 CONCAT16(-(uVar52 <= LIFT_LANE(auVar62, 12, 2)),
                                          CONCAT15(-(uVar50 <= LIFT_LANE(auVar62, 10, 2)),
                                                   CONCAT14(-(uVar48 <= LIFT_LANE(auVar62, 8, 2)),
                                                            CONCAT13(-(uVar45 <= LIFT_LANE(auVar62, 6, 2)),
                                                                     CONCAT12(-(uVar41 <=
                                                                               LIFT_LANE(auVar62, 4, 2)),
                                                                              CONCAT11(-(uVar38 <=
                                                                                        LIFT_LANE(auVar62, 2, 2)),-(uVar34 <= LIFT_LANE(auVar62, 0, 2)))))))));
      LIFT_LANE(auVar63, 0, 2) = (ushort)bVar29 + (ushort)bVar29;
      LIFT_LANE(auVar63, 2, 2) = (ushort)bVar30 + (ushort)bVar30;
      LIFT_LANE(auVar63, 4, 2) = (ushort)bVar31 + (ushort)bVar31;
      LIFT_LANE(auVar63, 6, 2) = (ushort)bVar32 + (ushort)bVar32;
      LIFT_LANE(auVar63, 8, 2) = (ushort)bVar56 + (ushort)bVar56;
      LIFT_LANE(auVar63, 10, 2) = (ushort)bVar57 + (ushort)bVar57;
      LIFT_LANE(auVar63, 12, 2) = (ushort)bVar58 + (ushort)bVar58;
      LIFT_LANE(auVar63, 14, 2) = (ushort)bVar59 + (ushort)bVar59;
      bVar40 = (byte)uVar72;
      bVar43 = (byte)(uVar72 >> 8);
      bVar44 = (byte)(uVar72 >> 0x10);
      bVar47 = (byte)(uVar72 >> 0x18);
      bVar65 = (byte)(uVar72 >> 0x20);
      bVar66 = (byte)(uVar72 >> 0x28);
      bVar67 = (byte)(uVar72 >> 0x30);
      bVar68 = (byte)(uVar72 >> 0x38);
      uVar35 = (decltype(uVar35))MP_INT_ABS((ushort)bVar40 - (ushort)bVar29);
      uVar39 = (decltype(uVar39))MP_INT_ABS((ushort)bVar43 - (ushort)bVar30);
      uVar42 = (decltype(uVar42))MP_INT_ABS((ushort)bVar44 - (ushort)bVar31);
      uVar46 = (decltype(uVar46))MP_INT_ABS((ushort)bVar47 - (ushort)bVar32);
      uVar49 = (decltype(uVar49))MP_INT_ABS((ushort)bVar65 - (ushort)bVar56);
      uVar51 = (decltype(uVar51))MP_INT_ABS((ushort)bVar66 - (ushort)bVar57);
      uVar53 = (decltype(uVar53))MP_INT_ABS((ushort)bVar67 - (ushort)bVar58);
      uVar55 = (decltype(uVar55))MP_INT_ABS((ushort)bVar68 - (ushort)bVar59);
      uVar19 = uVar18 ^ (uVar18 ^ LIFT_LANE(auVar64, 0, 8)) &
                        CONCAT17(-(uVar27 <= LIFT_LANE(auVar62, 14, 2)) & -(uVar27 <= uVar54),
                                 CONCAT16(-(uVar26 <= LIFT_LANE(auVar62, 12, 2)) & -(uVar26 <= uVar52),
                                          CONCAT15(-(uVar25 <= LIFT_LANE(auVar62, 10, 2)) & -(uVar25 <= uVar50)
                                                   ,CONCAT14(-(uVar24 <= LIFT_LANE(auVar62, 8, 2)) &
                                                             -(uVar24 <= uVar48),
                                                             CONCAT13(-(uVar23 <= LIFT_LANE(auVar62, 6, 2)) &
                                                                      -(uVar23 <= uVar45),
                                                                      CONCAT12(-(uVar22 <=
                                                                                LIFT_LANE(auVar62, 4, 2)) &
                                                                               -(uVar22 <= uVar41),
                                                                               CONCAT11(-(uVar21 <=
                                                                                         LIFT_LANE(auVar62, 2, 2)) & -(uVar21 <= uVar38),
                                                  -(uVar17 <= LIFT_LANE(auVar62, 0, 2)) & -(uVar17 <= uVar34)))
                                                  )))));
      uVar74 = (decltype(uVar74))NEON_ext(uVar75,uVar73,3,1);
      uVar28 = (decltype(uVar28))NEON_ext(uVar7,uVar37,6,1);
      uVar18 = (decltype(uVar18))NEON_ext(uVar37,uVar37,1,1);
      bVar8 = (char)uVar75 + (char)uVar19;
      bVar10 = (char)((ulong)uVar75 >> 8) + (char)(uVar19 >> 8);
      bVar11 = (char)((ulong)uVar75 >> 0x10) + (char)(uVar19 >> 0x10);
      bVar12 = (char)((ulong)uVar75 >> 0x18) + (char)(uVar19 >> 0x18);
      uVar9 = (decltype(uVar9))CONCAT13(bVar12,CONCAT12(bVar11,CONCAT11(bVar10,bVar8)));
      bVar13 = (char)((ulong)uVar75 >> 0x20) + (char)(uVar19 >> 0x20);
      bVar14 = (char)((ulong)uVar75 >> 0x28) + (char)(uVar19 >> 0x28);
      bVar15 = (char)((ulong)uVar75 >> 0x30) + (char)(uVar19 >> 0x30);
      bVar16 = (char)((ulong)uVar75 >> 0x38) + (char)(uVar19 >> 0x38);
      uVar17 = (decltype(uVar17))MP_INT_ABS((ushort)bVar8 - (ushort)bVar29);
      uVar21 = (decltype(uVar21))MP_INT_ABS((ushort)bVar10 - (ushort)bVar30);
      uVar22 = (decltype(uVar22))MP_INT_ABS((ushort)bVar11 - (ushort)bVar31);
      uVar23 = (decltype(uVar23))MP_INT_ABS((ushort)bVar12 - (ushort)bVar32);
      uVar24 = (decltype(uVar24))MP_INT_ABS((ushort)bVar13 - (ushort)bVar56);
      uVar25 = (decltype(uVar25))MP_INT_ABS((ushort)bVar14 - (ushort)bVar57);
      uVar26 = (decltype(uVar26))MP_INT_ABS((ushort)bVar15 - (ushort)bVar58);
      uVar27 = (decltype(uVar27))MP_INT_ABS((ushort)bVar16 - (ushort)bVar59);
      LIFT_LANE(auVar4, 2, 1) = (char)((ushort)bVar10 + (ushort)bVar43);
      LIFT_LANE(auVar4, 0, 2) = (ushort)bVar8 + (ushort)bVar40;
      LIFT_LANE(auVar4, 3, 1) = (char)((ushort)((ushort)bVar10 + (ushort)bVar43) >> 8);
      LIFT_LANE(auVar4, 4, 1) = (char)((ushort)bVar11 + (ushort)bVar44);
      LIFT_LANE(auVar4, 5, 1) = (char)((ushort)((ushort)bVar11 + (ushort)bVar44) >> 8);
      LIFT_LANE(auVar4, 6, 1) = (char)((ushort)bVar12 + (ushort)bVar47);
      LIFT_LANE(auVar4, 7, 1) = (char)((ushort)((ushort)bVar12 + (ushort)bVar47) >> 8);
      LIFT_LANE(auVar4, 8, 2) = (ushort)bVar13 + (ushort)bVar65;
      LIFT_LANE(auVar4, 10, 2) = (ushort)bVar14 + (ushort)bVar66;
      LIFT_LANE(auVar4, 12, 2) = (ushort)bVar15 + (ushort)bVar67;
      LIFT_LANE(auVar4, 14, 2) = (ushort)bVar16 + (ushort)bVar68;
      auVar64 = NEON_uabd(auVar4,auVar63,2);
      uVar7 = uVar7 ^ (uVar7 ^ uVar72) &
                      CONCAT17(-(uVar27 <= LIFT_LANE(auVar64, 14, 2)),
                               CONCAT16(-(uVar26 <= LIFT_LANE(auVar64, 12, 2)),
                                        CONCAT15(-(uVar25 <= LIFT_LANE(auVar64, 10, 2)),
                                                 CONCAT14(-(uVar24 <= LIFT_LANE(auVar64, 8, 2)),
                                                          CONCAT13(-(uVar23 <= LIFT_LANE(auVar64, 6, 2)),
                                                                   CONCAT12(-(uVar22 <=
                                                                             LIFT_LANE(auVar64, 4, 2)),
                                                                            CONCAT11(-(uVar21 <=
                                                                                      LIFT_LANE(auVar64, 2, 2))
                                                                                     ,-(uVar17 <=
                                                                                       LIFT_LANE(auVar64, 0, 2)
                                                                                       ))))))));
      bVar8 = (byte)uVar28;
      bVar10 = (byte)(uVar28 >> 8);
      bVar11 = (byte)(uVar28 >> 0x10);
      bVar12 = (byte)(uVar28 >> 0x18);
      bVar29 = (byte)(uVar28 >> 0x20);
      bVar30 = (byte)(uVar28 >> 0x28);
      bVar31 = (byte)(uVar28 >> 0x30);
      bVar32 = (byte)(uVar28 >> 0x38);
      uVar34 = (decltype(uVar34))MP_INT_ABS((ushort)bVar8 - (ushort)bVar40);
      uVar38 = (decltype(uVar38))MP_INT_ABS((ushort)bVar10 - (ushort)bVar43);
      uVar41 = (decltype(uVar41))MP_INT_ABS((ushort)bVar11 - (ushort)bVar44);
      uVar45 = (decltype(uVar45))MP_INT_ABS((ushort)bVar12 - (ushort)bVar47);
      uVar48 = (decltype(uVar48))MP_INT_ABS((ushort)bVar29 - (ushort)bVar65);
      uVar50 = (decltype(uVar50))MP_INT_ABS((ushort)bVar30 - (ushort)bVar66);
      uVar52 = (decltype(uVar52))MP_INT_ABS((ushort)bVar31 - (ushort)bVar67);
      uVar54 = (decltype(uVar54))MP_INT_ABS((ushort)bVar32 - (ushort)bVar68);
      uVar7 = uVar7 ^ (uVar7 ^ CONCAT17(bVar16,CONCAT16(bVar15,CONCAT15(bVar14,CONCAT14(bVar13,uVar9
                                                                                       ))))) &
                      CONCAT17(-(uVar55 <= uVar27 && uVar55 <= LIFT_LANE(auVar64, 14, 2)),
                               CONCAT16(-(uVar53 <= uVar26 && uVar53 <= LIFT_LANE(auVar64, 12, 2)),
                                        CONCAT15(-(uVar51 <= uVar25 && uVar51 <= LIFT_LANE(auVar64, 10, 2)),
                                                 CONCAT14(-(uVar49 <= uVar24 &&
                                                           uVar49 <= LIFT_LANE(auVar64, 8, 2)),
                                                          CONCAT13(-(uVar46 <= uVar23 &&
                                                                    uVar46 <= LIFT_LANE(auVar64, 6, 2)),
                                                                   CONCAT12(-(uVar42 <=
                                                                             LIFT_LANE(auVar64, 4, 2)) &
                                                                            -(uVar42 <= uVar22),
                                                                            CONCAT11(-(uVar39 <=
                                                                                      LIFT_LANE(auVar64, 2, 2))
                                                                                     & -(uVar39 <=
                                                                                        uVar21),
                                                                                     -(uVar35 <=
                                                                                      LIFT_LANE(auVar64, 0, 2))
                                                                                     & -(uVar35 <=
                                                                                        uVar17))))))
                                       ));
      uVar60 = (decltype(uVar60))NEON_ext(uVar75,uVar73,6,1);
      uVar75 = *puVar2;
      bVar56 = (char)uVar74 + (char)uVar7;
      bVar57 = (char)((ulong)uVar74 >> 8) + (char)(uVar7 >> 8);
      bVar58 = (char)((ulong)uVar74 >> 0x10) + (char)(uVar7 >> 0x10);
      bVar59 = (char)((ulong)uVar74 >> 0x18) + (char)(uVar7 >> 0x18);
      bVar13 = (char)((ulong)uVar74 >> 0x20) + (char)(uVar7 >> 0x20);
      bVar14 = (char)((ulong)uVar74 >> 0x28) + (char)(uVar7 >> 0x28);
      bVar15 = (char)((ulong)uVar74 >> 0x30) + (char)(uVar7 >> 0x30);
      bVar16 = (char)((ulong)uVar74 >> 0x38) + (char)(uVar7 >> 0x38);
      uVar35 = (decltype(uVar35))MP_INT_ABS((ushort)bVar56 - (ushort)bVar40);
      uVar39 = (decltype(uVar39))MP_INT_ABS((ushort)bVar57 - (ushort)bVar43);
      uVar42 = (decltype(uVar42))MP_INT_ABS((ushort)bVar58 - (ushort)bVar44);
      uVar46 = (decltype(uVar46))MP_INT_ABS((ushort)bVar59 - (ushort)bVar47);
      uVar49 = (decltype(uVar49))MP_INT_ABS((ushort)bVar13 - (ushort)bVar65);
      uVar51 = (decltype(uVar51))MP_INT_ABS((ushort)bVar14 - (ushort)bVar66);
      uVar53 = (decltype(uVar53))MP_INT_ABS((ushort)bVar15 - (ushort)bVar67);
      uVar55 = (decltype(uVar55))MP_INT_ABS((ushort)bVar16 - (ushort)bVar68);
      LIFT_LANE(auVar20, 0, 2) = (ushort)bVar56 + (ushort)bVar8;
      LIFT_LANE(auVar20, 2, 2) = (ushort)bVar57 + (ushort)bVar10;
      LIFT_LANE(auVar20, 4, 2) = (ushort)bVar58 + (ushort)bVar11;
      LIFT_LANE(auVar20, 6, 2) = (ushort)bVar59 + (ushort)bVar12;
      LIFT_LANE(auVar20, 8, 2) = (ushort)bVar13 + (ushort)bVar29;
      LIFT_LANE(auVar20, 10, 2) = (ushort)bVar14 + (ushort)bVar30;
      LIFT_LANE(auVar20, 12, 2) = (ushort)bVar15 + (ushort)bVar31;
      LIFT_LANE(auVar20, 14, 2) = (ushort)bVar16 + (ushort)bVar32;
      LIFT_LANE(auVar5, 2, 1) = (char)((ushort)bVar43 + (ushort)bVar43);
      LIFT_LANE(auVar5, 0, 2) = (ushort)bVar40 + (ushort)bVar40;
      LIFT_LANE(auVar5, 3, 1) = (char)((ushort)((ushort)bVar43 + (ushort)bVar43) >> 8);
      LIFT_LANE(auVar5, 4, 1) = (char)((ushort)bVar44 + (ushort)bVar44);
      LIFT_LANE(auVar5, 5, 1) = (char)((ushort)((ushort)bVar44 + (ushort)bVar44) >> 8);
      LIFT_LANE(auVar5, 6, 1) = (char)((ushort)bVar47 + (ushort)bVar47);
      LIFT_LANE(auVar5, 7, 1) = (char)((ushort)((ushort)bVar47 + (ushort)bVar47) >> 8);
      LIFT_LANE(auVar5, 8, 2) = (ushort)bVar65 + (ushort)bVar65;
      LIFT_LANE(auVar5, 10, 2) = (ushort)bVar66 + (ushort)bVar66;
      LIFT_LANE(auVar5, 12, 2) = (ushort)bVar67 + (ushort)bVar67;
      LIFT_LANE(auVar5, 14, 2) = (ushort)bVar68 + (ushort)bVar68;
      auVar64 = NEON_uabd(auVar20,auVar5,2);
      uVar72 = uVar72 ^ (uVar72 ^ uVar28) &
                        CONCAT17(-(uVar55 <= LIFT_LANE(auVar64, 14, 2)),
                                 CONCAT16(-(uVar53 <= LIFT_LANE(auVar64, 12, 2)),
                                          CONCAT15(-(uVar51 <= LIFT_LANE(auVar64, 10, 2)),
                                                   CONCAT14(-(uVar49 <= LIFT_LANE(auVar64, 8, 2)),
                                                            CONCAT13(-(uVar46 <= LIFT_LANE(auVar64, 6, 2)),
                                                                     CONCAT12(-(uVar42 <=
                                                                               LIFT_LANE(auVar64, 4, 2)),
                                                                              CONCAT11(-(uVar39 <=
                                                                                        LIFT_LANE(auVar64, 2, 2)),-(uVar35 <= LIFT_LANE(auVar64, 0, 2)))))))));
      bVar65 = (byte)(uVar18 >> 8);
      bVar66 = (byte)(uVar18 >> 0x10);
      bVar67 = (byte)(uVar18 >> 0x18);
      bVar68 = (byte)(uVar18 >> 0x20);
      bVar69 = (byte)(uVar18 >> 0x28);
      bVar70 = (byte)(uVar18 >> 0x30);
      bVar71 = (byte)(uVar18 >> 0x38);
      uVar17 = (decltype(uVar17))MP_INT_ABS((ushort)(byte)uVar18 - (ushort)bVar8);
      uVar21 = (decltype(uVar21))MP_INT_ABS((ushort)bVar65 - (ushort)bVar10);
      uVar22 = (decltype(uVar22))MP_INT_ABS((ushort)bVar66 - (ushort)bVar11);
      uVar23 = (decltype(uVar23))MP_INT_ABS((ushort)bVar67 - (ushort)bVar12);
      uVar24 = (decltype(uVar24))MP_INT_ABS((ushort)bVar68 - (ushort)bVar29);
      uVar25 = (decltype(uVar25))MP_INT_ABS((ushort)bVar69 - (ushort)bVar30);
      uVar26 = (decltype(uVar26))MP_INT_ABS((ushort)bVar70 - (ushort)bVar31);
      uVar27 = (decltype(uVar27))MP_INT_ABS((ushort)bVar71 - (ushort)bVar32);
      uVar72 = uVar72 ^ (uVar72 ^ CONCAT17(bVar16,CONCAT16(bVar15,CONCAT15(bVar14,CONCAT14(bVar13,
                                                  CONCAT13(bVar59,CONCAT12(bVar58,CONCAT11(bVar57,
                                                  bVar56)))))))) &
                        CONCAT17(-(uVar54 <= uVar55 && uVar54 <= LIFT_LANE(auVar64, 14, 2)),
                                 CONCAT16(-(uVar52 <= uVar53 && uVar52 <= LIFT_LANE(auVar64, 12, 2)),
                                          CONCAT15(-(uVar50 <= uVar51 && uVar50 <= LIFT_LANE(auVar64, 10, 2)),
                                                   CONCAT14(-(uVar48 <= uVar49 &&
                                                             uVar48 <= LIFT_LANE(auVar64, 8, 2)),
                                                            CONCAT13(-(uVar45 <= uVar46 &&
                                                                      uVar45 <= LIFT_LANE(auVar64, 6, 2)),
                                                                     CONCAT12(-(uVar41 <=
                                                                               LIFT_LANE(auVar64, 4, 2)) &
                                                                              -(uVar41 <= uVar42),
                                                                              CONCAT11(-(uVar38 <=
                                                                                        LIFT_LANE(auVar64, 2, 2)) & -(uVar38 <= uVar39),
                                                  -(uVar34 <= LIFT_LANE(auVar64, 0, 2)) & -(uVar34 <= uVar35)))
                                                  )))));
      puVar1 = (undefined8 *)((long)param_2 + 0x14);
      uVar73 = (decltype(uVar73))NEON_ext(uVar73,uVar73,1,1);
      bVar13 = (char)uVar60 + (char)uVar72;
      bVar14 = (char)((ulong)uVar60 >> 8) + (char)(uVar72 >> 8);
      bVar15 = (char)((ulong)uVar60 >> 0x10) + (char)(uVar72 >> 0x10);
      bVar16 = (char)((ulong)uVar60 >> 0x18) + (char)(uVar72 >> 0x18);
      uVar36 = (decltype(uVar36))CONCAT13(bVar16,CONCAT12(bVar15,CONCAT11(bVar14,bVar13)));
      bVar40 = (char)((ulong)uVar60 >> 0x20) + (char)(uVar72 >> 0x20);
      bVar43 = (char)((ulong)uVar60 >> 0x28) + (char)(uVar72 >> 0x28);
      bVar44 = (char)((ulong)uVar60 >> 0x30) + (char)(uVar72 >> 0x30);
      bVar47 = (char)((ulong)uVar60 >> 0x38) + (char)(uVar72 >> 0x38);
      uVar34 = (decltype(uVar34))MP_INT_ABS((ushort)bVar13 - (ushort)bVar8);
      uVar38 = (decltype(uVar38))MP_INT_ABS((ushort)bVar14 - (ushort)bVar10);
      uVar41 = (decltype(uVar41))MP_INT_ABS((ushort)bVar15 - (ushort)bVar11);
      uVar45 = (decltype(uVar45))MP_INT_ABS((ushort)bVar16 - (ushort)bVar12);
      uVar48 = (decltype(uVar48))MP_INT_ABS((ushort)bVar40 - (ushort)bVar29);
      uVar50 = (decltype(uVar50))MP_INT_ABS((ushort)bVar43 - (ushort)bVar30);
      uVar52 = (decltype(uVar52))MP_INT_ABS((ushort)bVar44 - (ushort)bVar31);
      uVar54 = (decltype(uVar54))MP_INT_ABS((ushort)bVar47 - (ushort)bVar32);
      LIFT_LANE(auVar33, 0, 2) = (ushort)bVar13 + (ushort)(byte)uVar18;
      LIFT_LANE(auVar33, 2, 2) = (ushort)bVar14 + (ushort)bVar65;
      LIFT_LANE(auVar33, 4, 2) = (ushort)bVar15 + (ushort)bVar66;
      LIFT_LANE(auVar33, 6, 2) = (ushort)bVar16 + (ushort)bVar67;
      LIFT_LANE(auVar33, 8, 2) = (ushort)bVar40 + (ushort)bVar68;
      LIFT_LANE(auVar33, 10, 2) = (ushort)bVar43 + (ushort)bVar69;
      LIFT_LANE(auVar33, 12, 2) = (ushort)bVar44 + (ushort)bVar70;
      LIFT_LANE(auVar33, 14, 2) = (ushort)bVar47 + (ushort)bVar71;
      LIFT_LANE(auVar6, 2, 1) = (char)((ushort)bVar10 + (ushort)bVar10);
      LIFT_LANE(auVar6, 0, 2) = (ushort)bVar8 + (ushort)bVar8;
      LIFT_LANE(auVar6, 3, 1) = (char)((ushort)((ushort)bVar10 + (ushort)bVar10) >> 8);
      LIFT_LANE(auVar6, 4, 1) = (char)((ushort)bVar11 + (ushort)bVar11);
      LIFT_LANE(auVar6, 5, 1) = (char)((ushort)((ushort)bVar11 + (ushort)bVar11) >> 8);
      LIFT_LANE(auVar6, 6, 1) = (char)((ushort)bVar12 + (ushort)bVar12);
      LIFT_LANE(auVar6, 7, 1) = (char)((ushort)((ushort)bVar12 + (ushort)bVar12) >> 8);
      LIFT_LANE(auVar6, 8, 2) = (ushort)bVar29 + (ushort)bVar29;
      LIFT_LANE(auVar6, 10, 2) = (ushort)bVar30 + (ushort)bVar30;
      LIFT_LANE(auVar6, 12, 2) = (ushort)bVar31 + (ushort)bVar31;
      LIFT_LANE(auVar6, 14, 2) = (ushort)bVar32 + (ushort)bVar32;
      auVar64 = NEON_uabd(auVar33,auVar6,2);
      uVar28 = uVar28 ^ (uVar28 ^ uVar18) &
                        CONCAT17(-(uVar54 <= LIFT_LANE(auVar64, 14, 2)),
                                 CONCAT16(-(uVar52 <= LIFT_LANE(auVar64, 12, 2)),
                                          CONCAT15(-(uVar50 <= LIFT_LANE(auVar64, 10, 2)),
                                                   CONCAT14(-(uVar48 <= LIFT_LANE(auVar64, 8, 2)),
                                                            CONCAT13(-(uVar45 <= LIFT_LANE(auVar64, 6, 2)),
                                                                     CONCAT12(-(uVar41 <=
                                                                               LIFT_LANE(auVar64, 4, 2)),
                                                                              CONCAT11(-(uVar38 <=
                                                                                        LIFT_LANE(auVar64, 2, 2)),-(uVar34 <= LIFT_LANE(auVar64, 0, 2)))))))));
      uVar28 = uVar28 ^ (uVar28 ^ CONCAT17(bVar47,CONCAT16(bVar44,CONCAT15(bVar43,CONCAT14(bVar40,
                                                  uVar36))))) &
                        CONCAT17(-(uVar27 <= uVar54 && uVar27 <= LIFT_LANE(auVar64, 14, 2)),
                                 CONCAT16(-(uVar26 <= uVar52 && uVar26 <= LIFT_LANE(auVar64, 12, 2)),
                                          CONCAT15(-(uVar25 <= uVar50 && uVar25 <= LIFT_LANE(auVar64, 10, 2)),
                                                   CONCAT14(-(uVar24 <= uVar48 &&
                                                             uVar24 <= LIFT_LANE(auVar64, 8, 2)),
                                                            CONCAT13(-(uVar23 <= uVar45 &&
                                                                      uVar23 <= LIFT_LANE(auVar64, 6, 2)),
                                                                     CONCAT12(-(uVar22 <=
                                                                               LIFT_LANE(auVar64, 4, 2)) &
                                                                              -(uVar22 <= uVar41),
                                                                              CONCAT11(-(uVar21 <=
                                                                                        LIFT_LANE(auVar64, 2, 2)) & -(uVar21 <= uVar38),
                                                  -(uVar17 <= LIFT_LANE(auVar64, 0, 2)) & -(uVar17 <= uVar34)))
                                                  )))));
      LIFT_LANE(auVar64, 0, 4) =
           CONCAT13((char)((ulong)uVar73 >> 0x18) + (char)(uVar28 >> 0x18),
                    CONCAT12((char)((ulong)uVar73 >> 0x10) + (char)(uVar28 >> 0x10),
                             CONCAT11((char)((ulong)uVar73 >> 8) + (char)(uVar28 >> 8),
                                      (char)uVar73 + (char)uVar28)));
      LIFT_LANE(auVar64, 4, 1) = (char)((ulong)uVar73 >> 0x20) + (char)(uVar28 >> 0x20);
      LIFT_LANE(auVar64, 5, 1) = (char)((ulong)uVar73 >> 0x28) + (char)(uVar28 >> 0x28);
      LIFT_LANE(auVar64, 6, 1) = (char)((ulong)uVar73 >> 0x30) + (char)(uVar28 >> 0x30);
      LIFT_LANE(auVar64, 7, 1) = (char)((ulong)uVar73 >> 0x38) + (char)(uVar28 >> 0x38);
      LIFT_LANE(auVar64, 8, 8) = 0;
      *(undefined4 *)param_2 = uVar9;
      *(uint *)((long)param_2 + 3) = CONCAT13(bVar59,CONCAT12(bVar58,CONCAT11(bVar57,bVar56)));
      *(undefined4 *)((long)param_2 + 6) = uVar36;
      *(undefined4 *)((long)param_2 + 9) = LIFT_LANE(auVar64, 0, 4);
      param_3 = (ulong *)((long)param_3 + 0xc);
      param_2 = puVar2;
      uVar73 = *puVar1;
    } while ((void *)puVar2 < (void *)puVar3);
  }
  return;
}


static lift_fn_register lift_reg_png_read_filter_row_paeth3_neon(0x87b2a4UL, (void *)static_cast<void (*)(long, undefined8 *, ulong *)>(&png_read_filter_row_paeth3_neon));
