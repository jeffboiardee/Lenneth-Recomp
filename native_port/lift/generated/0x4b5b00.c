#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setEnableTouch @ 0x4b5b00

/* LoopScrollAttachment_setEnableTouch(bool) */

void __thiscall LoopScrollAttachment_setEnableTouch(LoopScrollAttachment *self,bool param_1)

{
  ulong uVar1;
  long lVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar6;
  long lVar5;
  
  lVar2 = *(long *)(((unsigned char *)self) + 8);
  lVar3 = *(long *)(((unsigned char *)self) + 0x10);
  if (lVar3 != lVar2) {
    uVar1 = 1;
    uVar6 = 0;
    do {
      uVar4 = uVar1;
      lVar5 = *(long *)(lVar2 + uVar6 * 8);
      if (*(char *)(lVar5 + 5) != '\0') {
        *(bool *)(lVar5 + 6) = param_1;
        lVar2 = *(long *)(((unsigned char *)self) + 8);
        lVar3 = *(long *)(((unsigned char *)self) + 0x10);
      }
      uVar1 = (ulong)((int)uVar4 + 1);
      uVar6 = uVar4;
    } while (uVar4 < (ulong)(lVar3 - lVar2 >> 3));
  }
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_setEnableTouch(0x3b5b00UL, (void *)static_cast<void (*)(LoopScrollAttachment *, bool)>(&LoopScrollAttachment_setEnableTouch));
