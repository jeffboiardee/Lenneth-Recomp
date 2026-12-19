#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_003dbf74 @ 0x3dbf74

void FUN_003dbf74(long *param_1,long param_2) LIFT_C_LABEL("FUN_003dbf74");
void FUN_003dbf74(long *param_1,long param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  byte bVar5;
  long lVar6;
  
  lVar6 = *param_1;
  uVar1 = *(undefined1 *)(param_2 + 5);
  uVar2 = *(undefined1 *)(param_2 + 7);
  uVar3 = *(undefined1 *)(param_2 + 8);
  uVar4 = *(undefined1 *)(param_2 + 6);
  bVar5 = *(byte *)(param_2 + 0xb);
  *(uint *)(lVar6 + 0x34) =
       (uint)CONCAT11(*(undefined1 *)(param_2 + 9),*(undefined1 *)(param_2 + 10));
  *(uint *)(lVar6 + 0x38) = (uint)bVar5;
  *(uint *)(lVar6 + 0x30) = (uint)CONCAT11(uVar2,uVar3);
  *(uint *)(lVar6 + 0x2c) = (uint)CONCAT11(uVar1,uVar4);
  *(undefined4 *)(lVar6 + 0x28) = 0x4e;
  lift_icall((void *)(lVar6 + 8), param_1,1);
  *(byte *)(param_1 + 0x31) = bVar5;
  *(undefined4 *)((long)param_1 + 0x184) = 1;
  return;
}


static lift_fn_register lift_reg_FUN_003dbf74(0x2dbf74UL, (void *)static_cast<void (*)(long *, long)>(&FUN_003dbf74));
