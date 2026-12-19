#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_008143e4 @ 0x8143e4

undefined8 * FUN_008143e4(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3) LIFT_C_LABEL("FUN_008143e4");
undefined8 * FUN_008143e4(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  size_t sVar1;
  long lVar2;
  undefined8 *puVar3;
  long lVar4;
  undefined8 uVar5;
  long lVar6;
  long lVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  long lVar10;
  undefined8 *puVar11;
  
  if (param_1 + 1 == param_2) {
    uVar5 = *param_1;
    sVar1 = (long)param_3 - (long)param_2;
    if (sVar1 != 0) {
      memmove(param_1,param_2,sVar1);
    }
    param_2 = param_1 + ((long)sVar1 >> 3);
    *param_2 = (undefined8)(uVar5);
  }
  else if (param_2 + 1 == param_3) {
    uVar5 = param_3[-1];
    sVar1 = (long)(param_3 + -1) - (long)param_1;
    param_2 = param_3;
    if (sVar1 != 0) {
      param_2 = (undefined8 *)((long)param_3 - sVar1);
      memmove(param_2,param_1,sVar1);
    }
    *param_1 = (undefined8)(uVar5);
  }
  else {
    lVar4 = (long)param_2 - (long)param_1 >> 3;
    lVar2 = (long)param_3 - (long)param_2 >> 3;
    if (lVar4 == lVar2) {
      if (param_1 != param_2) {
        puVar3 = (undefined8 *)(param_2);
        do {
          uVar5 = *param_1;
          puVar11 = (undefined8 *)(param_1 + 1);
          *param_1 = (undefined8)(*puVar3);
          *puVar3 = (undefined8)(uVar5);
          puVar3 = (undefined8 *)(puVar3 + 1);
          param_1 = puVar11;
        } while (param_2 != puVar11);
      }
    }
    else {
      lVar10 = lVar4;
      lVar7 = lVar2;
      do {
        lVar6 = lVar7;
        lVar7 = 0;
        if (lVar6 != 0) {
          lVar7 = lVar10 / lVar6;
        }
        lVar7 = lVar10 - lVar7 * lVar6;
        lVar10 = lVar6;
      } while (lVar7 != 0);
      if (lVar6 != 0) {
        puVar3 = (undefined8 *)(param_1 + lVar6);
        do {
          puVar3 = (undefined8 *)(puVar3 + -1);
          uVar5 = *puVar3;
          puVar8 = (undefined8 *)(puVar3);
          puVar11 = (undefined8 *)(puVar3 + lVar4);
          do {
            puVar9 = (undefined8 *)(puVar11);
            lVar10 = (long)param_3 - (long)puVar9 >> 3;
            puVar11 = (undefined8 *)(puVar9 + lVar4);
            if (lVar10 <= lVar4) {
              puVar11 = (undefined8 *)(param_1 + (lVar4 - lVar10));
            }
            *puVar8 = (undefined8)(*puVar9);
            puVar8 = (undefined8 *)(puVar9);
          } while (puVar11 != puVar3);
          *puVar9 = (undefined8)(uVar5);
        } while (puVar3 != param_1);
      }
      param_2 = param_1 + lVar2;
    }
  }
  return param_2;
}


static lift_fn_register lift_reg_FUN_008143e4(0x7143e4UL, (void *)static_cast<undefined8 * (*)(undefined8 *, undefined8 *, undefined8 *)>(&FUN_008143e4));
