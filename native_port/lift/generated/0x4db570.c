#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ClearOTag @ 0x4db570

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* xpLibgpu_ClearOTag(unsigned long*, int) */

undefined8 xpLibgpu_ClearOTag(ulong *param_1,int param_2)

{
  uint uVar1;
  long lVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  ulong *puVar9;
  ulong uVar10;
  long lVar11;
  ulong uVar12;
  ulong uVar13;
  ulong uVar14;
  ulong uVar15;
  
  uVar1 = param_2 - 1;
  if (0 < (int)uVar1) {
    uVar6 = (ulong)uVar1;
    if (uVar1 < 4) {
      uVar8 = 0;
    }
    else {
      uVar8 = uVar6 & 0xfffffffc;
      puVar9 = (ulong *)(param_1 + 2);
      uVar10 = uVar8;
      lVar7 = (decltype(lVar7))lift_load(&_DAT_009c7220, 0, 8);
      lVar11 = (decltype(lVar11))lift_load(&_UNK_009c7228, 0, 8);
      do {
        lVar2 = lVar7 + 1;
        lVar3 = lVar11 + 1;
        lVar4 = lVar7 + 3;
        lVar5 = lVar11 + 3;
        uVar14 = (ulong)(param_1 + lVar2) & 0xfffffffffffffffc;
        uVar15 = (ulong)(param_1 + lVar3) & 0xfffffffffffffffc;
        uVar12 = (ulong)(param_1 + lVar4) & 0xfffffffffffffffc;
        uVar13 = (ulong)(param_1 + lVar5) & 0xfffffffffffffffc;
        lVar7 = lVar7 + 4;
        lVar11 = lVar11 + 4;
        uVar10 = uVar10 - 4;
        puVar9[-1] = CONCAT17((char)(uVar15 >> 0x38),
                              CONCAT16((char)(uVar15 >> 0x30),
                                       CONCAT15((char)(uVar15 >> 0x28),
                                                CONCAT14((char)(uVar15 >> 0x20),
                                                         CONCAT13((char)(uVar15 >> 0x18),
                                                                  CONCAT12((char)(uVar15 >> 0x10),
                                                                           CONCAT11((char)((ulong)(
                                                  param_1 + lVar3) >> 8),(char)uVar15)))))));
        puVar9[-2] = CONCAT17((char)(uVar14 >> 0x38),
                              CONCAT16((char)(uVar14 >> 0x30),
                                       CONCAT15((char)(uVar14 >> 0x28),
                                                CONCAT14((char)(uVar14 >> 0x20),
                                                         CONCAT13((char)(uVar14 >> 0x18),
                                                                  CONCAT12((char)(uVar14 >> 0x10),
                                                                           CONCAT11((char)((ulong)(
                                                  param_1 + lVar2) >> 8),(char)uVar14)))))));
        puVar9[1] = CONCAT17((char)(uVar13 >> 0x38),
                             CONCAT16((char)(uVar13 >> 0x30),
                                      CONCAT15((char)(uVar13 >> 0x28),
                                               CONCAT14((char)(uVar13 >> 0x20),
                                                        CONCAT13((char)(uVar13 >> 0x18),
                                                                 CONCAT12((char)(uVar13 >> 0x10),
                                                                          CONCAT11((char)((ulong)(
                                                  param_1 + lVar5) >> 8),(char)uVar13)))))));
        *puVar9 = CONCAT17((char)(uVar12 >> 0x38),
                           CONCAT16((char)(uVar12 >> 0x30),
                                    CONCAT15((char)(uVar12 >> 0x28),
                                             CONCAT14((char)(uVar12 >> 0x20),
                                                      CONCAT13((char)(uVar12 >> 0x18),
                                                               CONCAT12((char)(uVar12 >> 0x10),
                                                                        CONCAT11((char)((ulong)(
                                                  param_1 + lVar4) >> 8),(char)uVar12)))))));
        puVar9 = (ulong *)(puVar9 + 4);
      } while (uVar10 != 0);
      if (uVar8 == uVar6) goto LAB_004db61c;
    }
    lVar7 = uVar6 - uVar8;
    puVar9 = (ulong *)(param_1 + uVar8);
    do {
      lVar7 = lVar7 + -1;
      *puVar9 = (ulong)(puVar9 + 1) & 0xfffffffffffffffc;
      puVar9 = (ulong *)(puVar9 + 1);
    } while (lVar7 != 0);
  }
LAB_004db61c:
  param_1[(int)uVar1] = 0;
  return 0;
}


static lift_fn_register lift_reg_xpLibgpu_ClearOTag(0x3db570UL, (void *)static_cast<undefined8 (*)(ulong *, int)>(&xpLibgpu_ClearOTag));
