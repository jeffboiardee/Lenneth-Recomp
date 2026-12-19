#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeLineText @ 0x4bb3ec

/* CommonDialogTextDisp_changeLineText(int, char const*) */

void __thiscall
CommonDialogTextDisp_changeLineText(CommonDialogTextDisp *self,int param_1,char *param_2)

{
  bool bVar1;
  long lVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  
  lVar2 = *(long *)(((unsigned char *)self) + 0x10);
  lVar3 = *(long *)(((unsigned char *)self) + 0x18);
  if (lVar3 != lVar2) {
    uVar4 = 0;
    uVar5 = 1;
    do {
      if (*(int *)(lVar2 + uVar4 * 0x10 + 8) == param_1) {
        FLabel_setString(*(char **)(lVar2 + uVar4 * 0x10),param_2);
        lVar2 = *(long *)(((unsigned char *)self) + 0x10);
        lVar3 = *(long *)(((unsigned char *)self) + 0x18);
      }
      bVar1 = uVar5 < (ulong)(lVar3 - lVar2 >> 4);
      uVar4 = uVar5;
      uVar5 = (ulong)((int)uVar5 + 1);
    } while (bVar1);
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_changeLineText(0x3bb3ecUL, (void *)static_cast<void (*)(CommonDialogTextDisp *, int, char *)>(&CommonDialogTextDisp_changeLineText));
