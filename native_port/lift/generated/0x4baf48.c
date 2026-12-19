#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisible @ 0x4baf48

/* CommonDialogTextDisp_setVisible(bool) */

void __thiscall CommonDialogTextDisp_setVisible(CommonDialogTextDisp *self,bool param_1)

{
  long lVar1;
  long lVar2;
  ulong uVar3;
  
  lVar1 = *(long *)(((unsigned char *)self) + 0x10);
  if (*(long *)(((unsigned char *)self) + 0x18) != lVar1) {
    lVar2 = 0;
    uVar3 = 0;
    do {
      FLabel_setVisible(*(FLabel **)(lVar1 + lVar2),param_1);
      lVar1 = *(long *)(((unsigned char *)self) + 0x10);
      uVar3 = uVar3 + 1;
      lVar2 = lVar2 + 0x10;
    } while (uVar3 < (ulong)(*(long *)(((unsigned char *)self) + 0x18) - lVar1 >> 4));
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_setVisible(0x3baf48UL, (void *)static_cast<void (*)(CommonDialogTextDisp *, bool)>(&CommonDialogTextDisp_setVisible));
