#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099010c @ 0x99010c

undefined8 * FUN_0099010c(long *param_1,uint param_2,ulong param_3) LIFT_C_LABEL("FUN_0099010c");
undefined8 * FUN_0099010c(long *param_1,uint param_2,ulong param_3)

{
  undefined8 *puVar1;
  long lVar2;
  long lVar3;
  
  lVar3 = param_1[1];
  if (0x3b9ac9e8 < param_3) {
    lVar2 = *param_1;
    *(undefined4 *)(lVar2 + 0x2c) = 3;
    *(undefined4 *)(lVar2 + 0x28) = 0x38;
    lift_icall((void *)(*param_1), (void *)param_1);
  }
  if ((param_3 & 7) != 0) {
    param_3 = (param_3 + 8) - (param_3 & 7);
  }
  if (1 < param_2) {
    lVar2 = *param_1;
    *(uint *)(lVar2 + 0x2c) = param_2;
    *(undefined4 *)(lVar2 + 0x28) = 0xf;
    lift_icall((void *)(*param_1), param_1);
  }
  puVar1 = (undefined8 *)jpeg_get_large(param_1,param_3 + 0x18);
  if (puVar1 == (undefined8 *)0x0) {
    lVar2 = *param_1;
    *(undefined4 *)(lVar2 + 0x2c) = 4;
    *(undefined4 *)(lVar2 + 0x28) = 0x38;
    lift_icall((void *)(*param_1), param_1);
  }
  lVar2 = lVar3 + (long)(int)param_2 * 8;
  *(ulong *)(lVar3 + 0x98) = *(long *)(lVar3 + 0x98) + 0x18 + param_3;
  *puVar1 = (undefined8)(*(undefined8 *)(lVar2 + 0x78));
  puVar1[1] = (undefined8)(param_3);
  puVar1[2] = (undefined8)(0);
  *(undefined8 **)(lVar2 + 0x78) = puVar1;
  return puVar1 + 3;
}


static lift_fn_register lift_reg_FUN_0099010c(0x89010cUL, (void *)static_cast<undefined8 * (*)(long *, uint, ulong)>(&FUN_0099010c));
