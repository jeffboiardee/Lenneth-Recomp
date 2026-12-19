#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009848d0 @ 0x9848d0

undefined8 FUN_009848d0(long param_1) LIFT_C_LABEL("FUN_009848d0");
undefined8 FUN_009848d0(long param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  ulong uVar4;
  undefined8 *puVar5;
  
  if (*(int *)(param_1 + 0x24) != 0xcc) {
    lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 0x240)));
    *(undefined4 *)(param_1 + 0xa8) = 0;
    *(undefined4 *)(param_1 + 0x24) = 0xcc;
  }
  if (*(int *)(*(long *)(param_1 + 0x240) + 0x10) != 0) {
    uVar4 = (ulong)*(uint *)(param_1 + 0xa8);
    do {
      while( true ) {
        uVar1 = *(uint *)(param_1 + 0x8c);
        uVar3 = (uint)uVar4;
        if (uVar1 <= uVar3) break;
        puVar5 = (undefined8 *)(*(undefined8 **)(param_1 + 0x10));
        if (puVar5 != (undefined8 *)0x0) {
          puVar5[1] = (undefined8)(uVar4);
          puVar5[2] = (undefined8)((ulong)uVar1);
          lift_fcall((unsigned long)(*puVar5));
          uVar3 = *(uint *)(param_1 + 0xa8);
        }
        lift_icall((void *)(*(long *)(param_1 + 0x248) + 8), param_1,0,(uint *)(param_1 + 0xa8),0);
        uVar4 = (ulong)*(uint *)(param_1 + 0xa8);
        if (*(uint *)(param_1 + 0xa8) == uVar3) {
          return 0;
        }
      }
      lift_icall((void *)(*(long *)(param_1 + 0x240) + 8), param_1);
      lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 0x240)), param_1);
      *(undefined4 *)(param_1 + 0xa8) = 0;
      uVar4 = 0;
    } while (*(int *)(*(long *)(param_1 + 0x240) + 0x10) != 0);
  }
  uVar2 = 0xce;
  if (*(int *)(param_1 + 0x5c) == 0) {
    uVar2 = 0xcd;
  }
  *(undefined4 *)(param_1 + 0x24) = uVar2;
  return 1;
}


static lift_fn_register lift_reg_FUN_009848d0(0x8848d0UL, (void *)static_cast<undefined8 (*)(long)>(&FUN_009848d0));
