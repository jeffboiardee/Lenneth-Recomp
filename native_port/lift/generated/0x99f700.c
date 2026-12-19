#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099f700 @ 0x99f700

void FUN_0099f700(long param_1) LIFT_C_LABEL("FUN_0099f700");
void FUN_0099f700(long param_1)

{
  int iVar1;
  int iVar2;
  long lVar3;
  
  lVar3 = *(long *)(param_1 + 0x270);
  iVar2 = *(int *)(lVar3 + 0x20);
  iVar1 = iVar2 + 7;
  if (-1 < iVar2) {
    iVar1 = iVar2;
  }
  *(int *)(*(long *)(param_1 + 0x268) + 0x24) =
       *(int *)(*(long *)(param_1 + 0x268) + 0x24) + (iVar1 >> 3);
  *(undefined4 *)(lVar3 + 0x20) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_0099f700(0x89f700UL, (void *)static_cast<void (*)(long)>(&FUN_0099f700));
