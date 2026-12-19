#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setRestoreInit @ 0x3f96ac

/* fine_lib_Lib_PurchaseManager_setRestoreInit(lift_string) */

void __thiscall
fine_lib_Lib_PurchaseManager_setRestoreInit(Lib_PurchaseManager *self,
          lift_string *param_2)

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
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_PurchaseManager_setRestoreInit(0x2f96acUL, (void *)static_cast<void (*)(Lib_PurchaseManager *, lift_string *)>(&fine_lib_Lib_PurchaseManager_setRestoreInit));
