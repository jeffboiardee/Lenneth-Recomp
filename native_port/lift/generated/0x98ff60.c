#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098ff60 @ 0x98ff60

void FUN_0098ff60(long *param_1,uint param_2) LIFT_C_LABEL("FUN_0098ff60");
void FUN_0098ff60(long *param_1,uint param_2)

{
  long lVar1;
  long *plVar2;
  long lVar3;
  long lVar4;
  long lVar5;
  
  lVar5 = param_1[1];
  if (param_2 < 2) {
    if (param_2 == 1) {
      for (lVar1 = *(long *)(lVar5 + 0x88); lVar1 != 0; lVar1 = *(long *)(lVar1 + 0x30)) {
        while (*(int *)(lVar1 + 0x2c) != 0) {
          *(undefined4 *)(lVar1 + 0x2c) = 0;
          lift_icall((void *)(lVar1 + 0x48), param_1,lVar1 + 0x38);
          lVar1 = *(long *)(lVar1 + 0x30);
          if (lVar1 == 0) goto LAB_00990080;
        }
      }
LAB_00990080:
      lVar1 = *(long *)(lVar5 + 0x90);
      *(undefined8 *)(lVar5 + 0x88) = 0;
      for (; lVar1 != 0; lVar1 = *(long *)(lVar1 + 0x30)) {
        while (*(int *)(lVar1 + 0x2c) != 0) {
          *(undefined4 *)(lVar1 + 0x2c) = 0;
          lift_icall((void *)(lVar1 + 0x48), param_1,lVar1 + 0x38);
          lVar1 = *(long *)(lVar1 + 0x30);
          if (lVar1 == 0) goto LAB_009900bc;
        }
      }
LAB_009900bc:
      *(undefined8 *)(lVar5 + 0x90) = 0;
    }
  }
  else {
    lVar1 = *param_1;
    *(uint *)(lVar1 + 0x2c) = param_2;
    *(undefined4 *)(lVar1 + 0x28) = 0xf;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  lVar1 = lVar5 + (long)(int)param_2 * 8;
  plVar2 = (long *)(*(long **)(lVar1 + 0x78));
  *(undefined8 *)(lVar1 + 0x78) = 0;
  while (plVar2 != (long *)0x0) {
    lVar3 = *plVar2;
    lVar4 = plVar2[1] + plVar2[2] + 0x18;
    jpeg_free_large(param_1,plVar2,lVar4);
    *(long *)(lVar5 + 0x98) = *(long *)(lVar5 + 0x98) - lVar4;
    plVar2 = (long *)lVar3;
  }
  plVar2 = (long *)(*(long **)(lVar1 + 0x68));
  *(undefined8 *)(lVar1 + 0x68) = 0;
  while (plVar2 != (long *)0x0) {
    lVar4 = *plVar2;
    lVar1 = plVar2[1] + plVar2[2] + 0x18;
    jpeg_free_small(param_1,plVar2,lVar1);
    *(long *)(lVar5 + 0x98) = *(long *)(lVar5 + 0x98) - lVar1;
    plVar2 = (long *)lVar4;
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098ff60(0x88ff60UL, (void *)static_cast<void (*)(long *, uint)>(&FUN_0098ff60));
