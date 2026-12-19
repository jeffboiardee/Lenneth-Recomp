#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCustomButtonTouch @ 0x4bbd8c

/* CommonDialogButtons_setCustomButtonTouch(bool) */

void __thiscall CommonDialogButtons_setCustomButtonTouch(CommonDialogButtons *self,bool param_1)

{
  long lVar1;
  ulong uVar2;
  long lVar3;
  
  lVar3 = *(long *)(((unsigned char *)self) + 0x10);
  if (*(long *)(((unsigned char *)self) + 0x18) != lVar3) {
    lVar1 = 0;
    uVar2 = 0;
    do {
      if (*(char *)(lVar3 + lVar1 + 0x15) != '\0') {
        if (param_1) {
          *(undefined2 *)(*(long *)(lVar3 + lVar1) + 5) = 0x101;
        }
        else {
          *(undefined1 *)(*(long *)(lVar3 + lVar1) + 5) = 0;
        }
      }
      lVar3 = *(long *)(((unsigned char *)self) + 0x10);
      uVar2 = uVar2 + 1;
      lVar1 = lVar1 + 0x20;
    } while (uVar2 < (ulong)(*(long *)(((unsigned char *)self) + 0x18) - lVar3 >> 5));
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogButtons_setCustomButtonTouch(0x3bbd8cUL, (void *)static_cast<void (*)(CommonDialogButtons *, bool)>(&CommonDialogButtons_setCustomButtonTouch));
