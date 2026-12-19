#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_004e9ecc @ 0x4e9ecc

void FUN_004e9ecc(long *param_1) LIFT_C_LABEL("FUN_004e9ecc");
void FUN_004e9ecc(long *param_1)

{
  long *plVar1;
  undefined *puVar2;
  bool bVar3;
  ulong uVar4;
  long *plVar5;
  long lVar6;
  long *plVar7;
  long *plVar8;
  undefined8 *puVar9;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_instance__00bc2508, 0, 8);
  uVar4 = 0;
  plVar5 = (long *)param_1[3];
  while (plVar5 != param_1 + 2) {
    lVar6 = *plVar5;
    plVar1 = (long *)plVar5[1];
    *(long **)(lVar6 + 8) = plVar1;
    *plVar1 = lVar6;
    *plVar5 = (long)plVar5;
    plVar5[1] = (long)plVar5;
    plVar7 = (long *)(plVar5 + -2);
    lVar6 = *plVar7;
    plVar8 = (long *)plVar5[-1];
    *(long **)(lVar6 + 8) = plVar8;
    *plVar8 = lVar6;
    *plVar7 = (long)plVar7;
    plVar5[-1] = (long)plVar7;
    *(undefined4 *)(plVar5 + 3) = 0;
    plVar5[2] = 0;
    lVar6 = *(long *)puVar2;
    puVar9 = (undefined8 *)(*(undefined8 **)(lVar6 + 0xf4c20));
    plVar5[-1] = (long)puVar9;
    *puVar9 = (undefined8)(plVar7);
    *plVar7 = lVar6 + 0xf4c18;
    *(long **)(lVar6 + 0xf4c20) = plVar7;
    if ((0x270 < uVar4 >> 3) ||
       (bVar3 = plVar5 == plVar1, uVar4 = uVar4 + 1, plVar5 = plVar1, bVar3)) break;
  }
  lVar6 = *param_1;
  plVar5 = (long *)param_1[1];
  *(long **)(lVar6 + 8) = plVar5;
  *plVar5 = lVar6;
  *param_1 = (long)param_1;
  param_1[1] = (long)param_1;
  *(undefined4 *)(param_1 + 5) = 0;
  param_1[4] = param_1[4] & 0x3ff;
  plVar5 = (long *)(param_1 + 6);
  if ((int)*plVar5 != 0) {
    glDeleteTextures(1,plVar5);
    glGetError();
    *(undefined4 *)plVar5 = 0;
  }
  lVar6 = *(long *)puVar2;
  puVar9 = (undefined8 *)(*(undefined8 **)(lVar6 + 0xcc810));
  param_1[1] = (long)puVar9;
  *puVar9 = (undefined8)(param_1);
  *param_1 = lVar6 + 0xcc808;
  *(long **)(lVar6 + 0xcc810) = param_1;
  return;
}


static lift_fn_register lift_reg_FUN_004e9ecc(0x3e9eccUL, (void *)static_cast<void (*)(long *)>(&FUN_004e9ecc));
