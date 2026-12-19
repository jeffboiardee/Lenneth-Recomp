#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row_avg4_neon @ 0x97b1d8

void png_read_filter_row_avg4_neon(long param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar5;
  undefined4 *puVar4;
  undefined4 *puVar3;
  undefined8 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  
  puVar2 = (undefined4 *)((long)param_2 + *(long *)(param_1 + 8));
  if (param_2 < (void *)puVar2) {
    uVar6 = 0;
    do {
      uVar7 = *param_3;
      puVar3 = (undefined4 *)(param_3 + 1);
      puVar4 = (undefined4 *)(param_3 + 2);
      puVar5 = (undefined4 *)(param_3 + 3);
      uVar9 = param_3[4];
      uVar12 = param_3[5];
      uVar15 = param_3[6];
      uVar18 = param_3[7];
      param_3 = param_3 + 4;
      uVar8 = *param_2;
      uVar11 = param_2[1];
      uVar14 = param_2[2];
      uVar17 = param_2[3];
      uVar10 = param_2[4];
      uVar13 = param_2[5];
      uVar16 = param_2[6];
      uVar19 = param_2[7];
      puVar1 = (undefined4 *)(param_2 + 4);
      uVar6 = (decltype(uVar6))NEON_uhadd(uVar6,CONCAT17((char)((uint)uVar9 >> 0x18),
                                        CONCAT16((char)((uint)uVar9 >> 0x10),
                                                 CONCAT15((char)((uint)uVar9 >> 8),
                                                          CONCAT14((char)uVar9,uVar7)))),1);
      uVar7 = (decltype(uVar7))CONCAT13((char)((ulong)uVar6 >> 0x18) + (char)((uint)uVar8 >> 0x18),
                       CONCAT12((char)((ulong)uVar6 >> 0x10) + (char)((uint)uVar8 >> 0x10),
                                CONCAT11((char)((ulong)uVar6 >> 8) + (char)((uint)uVar8 >> 8),
                                         (char)uVar6 + (char)uVar8)));
      uVar6 = (decltype(uVar6))NEON_uhadd(CONCAT17((char)((ulong)uVar6 >> 0x38) + (char)((uint)uVar10 >> 0x18),
                                  CONCAT16((char)((ulong)uVar6 >> 0x30) +
                                           (char)((uint)uVar10 >> 0x10),
                                           CONCAT15((char)((ulong)uVar6 >> 0x28) +
                                                    (char)((uint)uVar10 >> 8),
                                                    CONCAT14((char)((ulong)uVar6 >> 0x20) +
                                                             (char)uVar10,uVar7)))),
                         CONCAT17((char)((uint)uVar12 >> 0x18),
                                  CONCAT16((char)((uint)uVar12 >> 0x10),
                                           CONCAT15((char)((uint)uVar12 >> 8),
                                                    CONCAT14((char)uVar12,*puVar3)))),1);
      uVar10 = (decltype(uVar10))CONCAT13((char)((ulong)uVar6 >> 0x18) + (char)((uint)uVar11 >> 0x18),
                        CONCAT12((char)((ulong)uVar6 >> 0x10) + (char)((uint)uVar11 >> 0x10),
                                 CONCAT11((char)((ulong)uVar6 >> 8) + (char)((uint)uVar11 >> 8),
                                          (char)uVar6 + (char)uVar11)));
      uVar6 = (decltype(uVar6))NEON_uhadd(CONCAT17((char)((ulong)uVar6 >> 0x38) + (char)((uint)uVar13 >> 0x18),
                                  CONCAT16((char)((ulong)uVar6 >> 0x30) +
                                           (char)((uint)uVar13 >> 0x10),
                                           CONCAT15((char)((ulong)uVar6 >> 0x28) +
                                                    (char)((uint)uVar13 >> 8),
                                                    CONCAT14((char)((ulong)uVar6 >> 0x20) +
                                                             (char)uVar13,uVar10)))),
                         CONCAT17((char)((uint)uVar15 >> 0x18),
                                  CONCAT16((char)((uint)uVar15 >> 0x10),
                                           CONCAT15((char)((uint)uVar15 >> 8),
                                                    CONCAT14((char)uVar15,*puVar4)))),1);
      uVar8 = (decltype(uVar8))CONCAT13((char)((ulong)uVar6 >> 0x18) + (char)((uint)uVar14 >> 0x18),
                       CONCAT12((char)((ulong)uVar6 >> 0x10) + (char)((uint)uVar14 >> 0x10),
                                CONCAT11((char)((ulong)uVar6 >> 8) + (char)((uint)uVar14 >> 8),
                                         (char)uVar6 + (char)uVar14)));
      uVar6 = (decltype(uVar6))NEON_uhadd(CONCAT17((char)((ulong)uVar6 >> 0x38) + (char)((uint)uVar16 >> 0x18),
                                  CONCAT16((char)((ulong)uVar6 >> 0x30) +
                                           (char)((uint)uVar16 >> 0x10),
                                           CONCAT15((char)((ulong)uVar6 >> 0x28) +
                                                    (char)((uint)uVar16 >> 8),
                                                    CONCAT14((char)((ulong)uVar6 >> 0x20) +
                                                             (char)uVar16,uVar8)))),
                         CONCAT17((char)((uint)uVar18 >> 0x18),
                                  CONCAT16((char)((uint)uVar18 >> 0x10),
                                           CONCAT15((char)((uint)uVar18 >> 8),
                                                    CONCAT14((char)uVar18,*puVar5)))),1);
      uVar9 = (decltype(uVar9))CONCAT13((char)((ulong)uVar6 >> 0x18) + (char)((uint)uVar17 >> 0x18),
                       CONCAT12((char)((ulong)uVar6 >> 0x10) + (char)((uint)uVar17 >> 0x10),
                                CONCAT11((char)((ulong)uVar6 >> 8) + (char)((uint)uVar17 >> 8),
                                         (char)uVar6 + (char)uVar17)));
      uVar6 = (decltype(uVar6))CONCAT17((char)((ulong)uVar6 >> 0x38) + (char)((uint)uVar19 >> 0x18),
                       CONCAT16((char)((ulong)uVar6 >> 0x30) + (char)((uint)uVar19 >> 0x10),
                                CONCAT15((char)((ulong)uVar6 >> 0x28) + (char)((uint)uVar19 >> 8),
                                         CONCAT14((char)((ulong)uVar6 >> 0x20) + (char)uVar19,uVar9)
                                        )));
      *param_2 = uVar7;
      param_2[1] = uVar10;
      param_2[2] = uVar8;
      param_2[3] = uVar9;
      param_2 = puVar1;
    } while ((void *)puVar1 < (void *)puVar2);
  }
  return;
}


static lift_fn_register lift_reg_png_read_filter_row_avg4_neon(0x87b1d8UL, (void *)static_cast<void (*)(long, undefined4 *, undefined4 *)>(&png_read_filter_row_avg4_neon));
