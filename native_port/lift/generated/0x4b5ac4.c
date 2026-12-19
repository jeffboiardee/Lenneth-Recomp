#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearTrigger @ 0x4b5ac4

/* LoopScrollAttachment_clearTrigger() */

void __thiscall LoopScrollAttachment_clearTrigger(LoopScrollAttachment *self)

{
  bool bVar1;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  
  lVar2 = *(long *)(((unsigned char *)self) + 8);
  if (*(long *)(((unsigned char *)self) + 0x10) != lVar2) {
    uVar3 = 0;
    uVar4 = 1;
    do {
      *(undefined1 *)(*(long *)(lVar2 + uVar3 * 8) + 0x11) = 1;
      lVar2 = *(long *)(((unsigned char *)self) + 8);
      bVar1 = uVar4 < (ulong)(*(long *)(((unsigned char *)self) + 0x10) - lVar2 >> 3);
      uVar3 = uVar4;
      uVar4 = (ulong)((int)uVar4 + 1);
    } while (bVar1);
  }
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_clearTrigger(0x3b5ac4UL, (void *)static_cast<void (*)(LoopScrollAttachment *)>(&LoopScrollAttachment_clearTrigger));
