#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetScroll @ 0x4bcb00

/* CommonDialog_resetScroll() */

void __thiscall CommonDialog_resetScroll(CommonDialog *self)

{
  if (*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18) != (ScrollModule *)0x0) {
    ScrollModule_resetScrollVal(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
    ScrollModule_resetButtonList(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
    *(undefined8 *)(((unsigned char *)self) + 0x290) = *(undefined8 *)(((unsigned char *)self) + 0x288);
    *(undefined8 *)(((unsigned char *)self) + 0x2a8) = *(undefined8 *)(((unsigned char *)self) + 0x2a0);
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_resetScroll(0x3bcb00UL, (void *)static_cast<void (*)(CommonDialog *)>(&CommonDialog_resetScroll));
