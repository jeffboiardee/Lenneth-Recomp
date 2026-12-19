#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099aa9c(...) LIFT_C_LABEL("FUN_0099aa9c");
extern "C" uint FUN_0099abb4(long *param_1,byte *param_2) LIFT_C_LABEL("FUN_0099abb4");
// FUN_0099b3f8 @ 0x99b3f8

undefined8 FUN_0099b3f8(long param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_0099b3f8");
undefined8 FUN_0099b3f8(long param_1,undefined8 *param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  long lVar4;
  
  lVar4 = *(long *)(param_1 + 0x270);
  if (*(int *)(param_1 + 0x174) != 0) {
    iVar3 = *(int *)(lVar4 + 0x4c);
    if (iVar3 == 0) {
      FUN_0099aa9c();
      iVar3 = *(int *)(lVar4 + 0x4c);
    }
    *(int *)(lVar4 + 0x4c) = iVar3 + -1;
  }
  uVar1 = *(uint *)(param_1 + 0x228);
  iVar3 = 0;
  if (0 < *(int *)(param_1 + 0x1f0)) {
    do {
      iVar3 = iVar3 + 1;
      iVar2 = FUN_0099abb4((long *)(param_1), (byte *)(lVar4 + 0x150));
      if (iVar2 != 0) {
        *(ushort *)*param_2 = (ushort)(1 << (ulong)(uVar1 & 0x1f)) | *(ushort *)*param_2;
      }
      param_2 = param_2 + 1;
    } while (iVar3 < *(int *)(param_1 + 0x1f0));
  }
  return 1;
}


static lift_fn_register lift_reg_FUN_0099b3f8(0x89b3f8UL, (void *)static_cast<undefined8 (*)(long, undefined8 *)>(&FUN_0099b3f8));
