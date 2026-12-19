#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099d09c @ 0x99d09c

void FUN_0099d09c(long param_1) LIFT_C_LABEL("FUN_0099d09c");
void FUN_0099d09c(long param_1)

{
  undefined8 uVar1;
  long lVar2;
  long lVar3;
  undefined8 *puVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  
  lVar11 = *(long *)(param_1 + 0x288);
  uVar1 = lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x400);
  puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
  *(undefined8 *)(lVar11 + 0x10) = uVar1;
  uVar1 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x400);
  puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
  *(undefined8 *)(lVar11 + 0x18) = uVar1;
  uVar1 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x800);
  puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 8));
  *(undefined8 *)(lVar11 + 0x20) = uVar1;
  lVar2 = lift_fcall((unsigned long)(*puVar4), param_1,1,0x800);
  *(long *)(lVar11 + 0x28) = lVar2;
  lVar10 = *(long *)(lVar11 + 0x10);
  lVar7 = 0x2c8c80;
  lVar9 = *(long *)(lVar11 + 0x18);
  lVar6 = 0x5b6900;
  lVar8 = *(long *)(lVar11 + 0x20);
  lVar5 = -0xe25100;
  lVar3 = -0xb2f480;
  lVar11 = 0;
  do {
    *(int *)(lVar10 + lVar11 * 4) = (int)((ulong)lVar3 >> 0x10);
    *(int *)(lVar9 + lVar11 * 4) = (int)((ulong)lVar5 >> 0x10);
    *(long *)(lVar8 + lVar11 * 8) = lVar6;
    *(long *)(lVar2 + lVar11 * 8) = lVar7;
    lVar11 = lVar11 + 1;
    lVar3 = lVar3 + 0x166e9;
    lVar5 = lVar5 + 0x1c5a2;
    lVar6 = lVar6 + -0xb6d2;
    lVar7 = lVar7 + -0x5819;
  } while (lVar11 != 0x100);
  return;
}


static lift_fn_register lift_reg_FUN_0099d09c(0x89d09cUL, (void *)static_cast<void (*)(long)>(&FUN_0099d09c));
