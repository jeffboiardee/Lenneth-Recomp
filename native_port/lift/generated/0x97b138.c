#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row_avg3_neon @ 0x97b138

void png_read_filter_row_avg3_neon(long param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined4 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined4 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  char cVar19;
  char cVar20;
  char cVar21;
  char cVar22;
  undefined8 uVar23;
  
  lVar6 = *(long *)(param_1 + 8);
  uVar12 = 0;
  uVar7 = param_2[1];
  uVar16 = *param_2;
  puVar1 = (undefined8 *)(param_2);
  while ((void *)puVar1 < (undefined8 *)((long)param_2 + lVar6)) {
    uVar10 = *param_3;
    uVar8 = param_3[1];
    uVar18 = (decltype(uVar18))NEON_ext(uVar10,uVar8,3,1);
    uVar17 = (decltype(uVar17))NEON_ext(uVar10,uVar8,6,1);
    uVar10 = (decltype(uVar10))NEON_uhadd(uVar12,uVar10,1);
    uVar15 = (decltype(uVar15))NEON_ext(uVar16,uVar7,3,1);
    uVar13 = (decltype(uVar13))NEON_ext(uVar16,uVar7,6,1);
    uVar23 = (decltype(uVar23))NEON_ext(uVar7,uVar7,1,1);
    cVar19 = (char)uVar16 + (char)uVar10;
    cVar20 = (char)((ulong)uVar16 >> 8) + (char)((ulong)uVar10 >> 8);
    cVar21 = (char)((ulong)uVar16 >> 0x10) + (char)((ulong)uVar10 >> 0x10);
    cVar22 = (char)((ulong)uVar16 >> 0x18) + (char)((ulong)uVar10 >> 0x18);
    uVar2 = (ulong)uVar16 >> 0x20;
    uVar3 = (ulong)uVar16 >> 0x28;
    uVar4 = (ulong)uVar16 >> 0x30;
    uVar5 = (ulong)uVar16 >> 0x38;
    uVar7 = *(undefined8 *)((long)puVar1 + 0x14);
    uVar12 = (decltype(uVar12))NEON_ext(uVar8,uVar8,1,1);
    uVar16 = *(undefined8 *)((long)puVar1 + 0xc);
    uVar8 = (decltype(uVar8))NEON_uhadd(CONCAT17((char)uVar5 + (char)((ulong)uVar10 >> 0x38),
                                CONCAT16((char)uVar4 + (char)((ulong)uVar10 >> 0x30),
                                         CONCAT15((char)uVar3 + (char)((ulong)uVar10 >> 0x28),
                                                  CONCAT14((char)uVar2 +
                                                           (char)((ulong)uVar10 >> 0x20),
                                                           CONCAT13(cVar22,CONCAT12(cVar21,CONCAT11(
                                                  cVar20,cVar19))))))),uVar18,1);
    uVar9 = (decltype(uVar9))CONCAT13((char)((ulong)uVar15 >> 0x18) + (char)((ulong)uVar8 >> 0x18),
                     CONCAT12((char)((ulong)uVar15 >> 0x10) + (char)((ulong)uVar8 >> 0x10),
                              CONCAT11((char)((ulong)uVar15 >> 8) + (char)((ulong)uVar8 >> 8),
                                       (char)uVar15 + (char)uVar8)));
    uVar8 = (decltype(uVar8))NEON_uhadd(CONCAT17((char)((ulong)uVar15 >> 0x38) + (char)((ulong)uVar8 >> 0x38),
                                CONCAT16((char)((ulong)uVar15 >> 0x30) +
                                         (char)((ulong)uVar8 >> 0x30),
                                         CONCAT15((char)((ulong)uVar15 >> 0x28) +
                                                  (char)((ulong)uVar8 >> 0x28),
                                                  CONCAT14((char)((ulong)uVar15 >> 0x20) +
                                                           (char)((ulong)uVar8 >> 0x20),uVar9)))),
                       uVar17,1);
    uVar14 = (decltype(uVar14))CONCAT13((char)((ulong)uVar13 >> 0x18) + (char)((ulong)uVar8 >> 0x18),
                      CONCAT12((char)((ulong)uVar13 >> 0x10) + (char)((ulong)uVar8 >> 0x10),
                               CONCAT11((char)((ulong)uVar13 >> 8) + (char)((ulong)uVar8 >> 8),
                                        (char)uVar13 + (char)uVar8)));
    uVar12 = (decltype(uVar12))NEON_uhadd(CONCAT17((char)((ulong)uVar13 >> 0x38) + (char)((ulong)uVar8 >> 0x38),
                                 CONCAT16((char)((ulong)uVar13 >> 0x30) +
                                          (char)((ulong)uVar8 >> 0x30),
                                          CONCAT15((char)((ulong)uVar13 >> 0x28) +
                                                   (char)((ulong)uVar8 >> 0x28),
                                                   CONCAT14((char)((ulong)uVar13 >> 0x20) +
                                                            (char)((ulong)uVar8 >> 0x20),uVar14)))),
                        uVar12,1);
    uVar11 = (decltype(uVar11))CONCAT13((char)((ulong)uVar23 >> 0x18) + (char)((ulong)uVar12 >> 0x18),
                      CONCAT12((char)((ulong)uVar23 >> 0x10) + (char)((ulong)uVar12 >> 0x10),
                               CONCAT11((char)((ulong)uVar23 >> 8) + (char)((ulong)uVar12 >> 8),
                                        (char)uVar23 + (char)uVar12)));
    uVar12 = (decltype(uVar12))CONCAT17((char)((ulong)uVar23 >> 0x38) + (char)((ulong)uVar12 >> 0x38),
                      CONCAT16((char)((ulong)uVar23 >> 0x30) + (char)((ulong)uVar12 >> 0x30),
                               CONCAT15((char)((ulong)uVar23 >> 0x28) +
                                        (char)((ulong)uVar12 >> 0x28),
                                        CONCAT14((char)((ulong)uVar23 >> 0x20) +
                                                 (char)((ulong)uVar12 >> 0x20),uVar11))));
    *(uint *)puVar1 = CONCAT13(cVar22,CONCAT12(cVar21,CONCAT11(cVar20,cVar19)));
    *(undefined4 *)((long)puVar1 + 3) = uVar9;
    *(undefined4 *)((long)puVar1 + 6) = uVar14;
    *(undefined4 *)((long)puVar1 + 9) = uVar11;
    param_3 = (undefined8 *)((long)param_3 + 0xc);
    puVar1 = (undefined8 *)((long)puVar1 + 0xc);
  }
  return;
}


static lift_fn_register lift_reg_png_read_filter_row_avg3_neon(0x87b138UL, (void *)static_cast<void (*)(long, undefined8 *, undefined8 *)>(&png_read_filter_row_avg3_neon));
