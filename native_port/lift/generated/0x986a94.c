#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00986a94 @ 0x986a94

undefined8 FUN_00986a94(long *param_1) LIFT_C_LABEL("FUN_00986a94");
undefined8 FUN_00986a94(long *param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  long lVar4;
  long lVar5;
  undefined1 *puVar6;
  undefined8 *puVar7;
  
  puVar7 = (undefined8 *)param_1[5];
  lVar4 = puVar7[1];
  puVar6 = (undefined1 *)*puVar7;
  if (lVar4 == 0) {
    iVar3 = lift_fcall((unsigned long)(puVar7[3]));
    if (iVar3 == 0) {
      return 0;
    }
    puVar6 = (undefined1 *)*puVar7;
    lVar4 = puVar7[1];
  }
  uVar2 = *puVar6;
  lVar4 = lVar4 + -1;
  puVar6 = (undefined1 *)(puVar6 + 1);
  if (lVar4 == 0) {
    iVar3 = lift_fcall((unsigned long)(puVar7[3]), param_1);
    if (iVar3 == 0) {
      return 0;
    }
    puVar6 = (undefined1 *)*puVar7;
    lVar4 = puVar7[1];
  }
  lVar5 = *param_1;
  uVar1 = *puVar6;
  *(undefined4 *)(lVar5 + 0x2c) = *(undefined4 *)((long)param_1 + 0x23c);
  *(undefined4 *)(lVar5 + 0x28) = 0x5d;
  lVar5 = (ulong)CONCAT11(uVar2,uVar1) - 2;
  *(int *)(*param_1 + 0x30) = (int)lVar5;
  lift_icall((void *)(*param_1 + 8), param_1,1);
  *puVar7 = (undefined8)(puVar6 + 1);
  puVar7[1] = (undefined8)(lVar4 + -1);
  if (lVar5 < 1) {
    return 1;
  }
  lift_icall((void *)(param_1[5] + 0x20), param_1,lVar5);
  return 1;
}

static lift_fn_register lift_reg_FUN_00986a94_886a94(0x886a94UL, (void *)static_cast<undefined8 (*)(long *)>(&FUN_00986a94));
