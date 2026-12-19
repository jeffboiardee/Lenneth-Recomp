#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_004e73e4 @ 0x4e73e4

void FUN_004e73e4(long param_1) LIFT_C_LABEL("FUN_004e73e4");
void FUN_004e73e4(long param_1)

{
  long lVar1;
  undefined *puVar2;
  long lVar3;
  long *plVar4;
  long lVar5;
  long *plVar6;
  undefined8 *puVar7;
  long *plVar8;
  
  plVar4 = (long *)(param_1 + 0x28400);
                    /* try { // try from 004e740c to 004e740f has its CatchHandler @ 004e74fc */
  free_align(*(void **)(param_1 + 0x28410));
  lVar3 = *plVar4;
  plVar8 = (long *)(*(long **)(param_1 + 0x28408));
  plVar6 = (long *)(param_1 + 0x283f0);
  *(long **)(lVar3 + 8) = plVar8;
  *plVar8 = lVar3;
  lVar3 = -0x400;
  *plVar4 = (long)plVar4;
  *(long **)(param_1 + 0x28408) = plVar4;
  do {
    lVar1 = *plVar6;
    plVar4 = (long *)plVar6[1];
    lVar3 = lVar3 + 0x10;
    *(long **)(lVar1 + 8) = plVar4;
    *plVar4 = lVar1;
    *plVar6 = (long)plVar6;
    plVar6[1] = (long)plVar6;
    puVar2 = (decltype(puVar2))lift_load(&PTR_s_instance__00bc2508, 0, 8);
    plVar6 = (long *)(plVar6 + -2);
  } while (lVar3 != 0);
  lVar3 = 0x28000;
  do {
    lVar1 = param_1 + lVar3;
    plVar4 = (long *)(lVar1 + -0x40);
    lVar5 = *plVar4;
    plVar6 = (long *)(*(long **)(lVar1 + -0x38));
    lVar3 = lVar3 + -0x50;
    *(long **)(lVar5 + 8) = plVar6;
    *plVar6 = lVar5;
    *plVar4 = (long)plVar4;
    *(long **)(lVar1 + -0x38) = plVar4;
    plVar8 = (long *)(lVar1 + -0x50);
    lVar5 = *plVar8;
    plVar6 = (long *)(*(long **)(lVar1 + -0x48));
    *(long **)(lVar5 + 8) = plVar6;
    *plVar6 = lVar5;
    *plVar8 = (long)plVar8;
    *(long **)(lVar1 + -0x48) = plVar8;
    *(undefined4 *)(lVar1 + -0x28) = 0;
    *(undefined8 *)(lVar1 + -0x30) = 0;
    lVar5 = *(long *)puVar2;
    puVar7 = (undefined8 *)(*(undefined8 **)(lVar5 + 0xf4c20));
    *(undefined8 **)(lVar1 + -0x48) = puVar7;
    *puVar7 = (undefined8)(plVar8);
    *plVar8 = lVar5 + 0xf4c18;
    *(long **)(lVar5 + 0xf4c20) = plVar8;
    lVar5 = *plVar4;
    plVar6 = (long *)(*(long **)(lVar1 + -0x38));
    *(long **)(lVar5 + 8) = plVar6;
    *plVar6 = lVar5;
    *plVar4 = (long)plVar4;
    *(long **)(lVar1 + -0x38) = plVar4;
    lVar5 = *plVar8;
    plVar4 = (long *)(*(long **)(lVar1 + -0x48));
    *(long **)(lVar5 + 8) = plVar4;
    *plVar4 = lVar5;
    *plVar8 = (long)plVar8;
    *(long **)(lVar1 + -0x48) = plVar8;
  } while (lVar3 != 0);
  return;
}


static lift_fn_register lift_reg_FUN_004e73e4(0x3e73e4UL, (void *)static_cast<void (*)(long)>(&FUN_004e73e4));
