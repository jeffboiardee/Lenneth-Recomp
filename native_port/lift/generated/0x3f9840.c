#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPurchaseInit @ 0x3f9840

/* fine_lib_Lib_PurchaseManager_setPurchaseInit(lift_string, lift_string) */

void __thiscall
fine_lib_Lib_PurchaseManager_setPurchaseInit(Lib_PurchaseManager *self,
          lift_string *param_2,
          lift_string *param_3)

{
  ulong uVar1;
  lift_string *pbVar2;
  
  if ((lift_string *)
      (((unsigned char *)self) + 0x28) != param_2) {
    uVar1 = *(ulong *)(((unsigned char *)param_2) + 8);
    pbVar2 = *(lift_string **)
              (((unsigned char *)param_2) + 0x10);
    if (((byte)*(byte *)param_2 & 1) == 0) {
      pbVar2 = (lift_string *)(((unsigned char *)param_2) + 1);
      uVar1 = (ulong)((byte)*(byte *)param_2 >> 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x28),(char *)pbVar2,uVar1);
  }
  if ((lift_string *)
      (((unsigned char *)self) + 0x10) != param_3) {
    uVar1 = *(ulong *)(((unsigned char *)param_3) + 8);
    pbVar2 = *(lift_string **)
              (((unsigned char *)param_3) + 0x10);
    if (((byte)*(byte *)param_3 & 1) == 0) {
      pbVar2 = (lift_string *)(((unsigned char *)param_3) + 1);
      uVar1 = (ulong)((byte)*(byte *)param_3 >> 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x10),(char *)pbVar2,uVar1);
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_PurchaseManager_setPurchaseInit(0x2f9840UL, (void *)static_cast<void (*)(Lib_PurchaseManager *, lift_string *, lift_string *)>(&fine_lib_Lib_PurchaseManager_setPurchaseInit));
