#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// windowCreateInner @ 0x4b9bcc

/* CommonDialogWindowBase_windowCreateInner() */

void __thiscall CommonDialogWindowBase_windowCreateInner(CommonDialogWindowBase *self)

{
  long *plVar1;
  
  plVar1 = (long *)**(undefined8 **)(*(long *)(((unsigned char *)self) + 8) + 8);
  *(undefined1 *)(*(undefined8 **)(*(long *)(((unsigned char *)self) + 8) + 8) + 3) = 1;
  lift_icall((void *)(*plVar1 + 0x138), plVar1,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
  lift_icall((void *)(*plVar1 + 0x160), plVar1,1);
  lift_icall((void *)(*plVar1 + 0x480), plVar1,0);
  if (*(int *)(((unsigned char *)self) + 0x198) == 0) {
    return;
  }
  plVar1 = (long *)(*(long **)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 8));
  lift_icall((void *)(*plVar1 + 0x138), plVar1,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
  plVar1 = (long *)(*(long **)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 8));
                    /* WARNING: Could not recover jumptable at 0x004b9c78. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar1 + 0x480), plVar1,0);
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_windowCreateInner(0x3b9bccUL, (void *)static_cast<void (*)(CommonDialogWindowBase *)>(&CommonDialogWindowBase_windowCreateInner));
