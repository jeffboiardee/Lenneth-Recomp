#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CommonDialogWindowBase @ 0x4b960c

/* CommonDialogWindowBase_dtor() */

void __thiscall CommonDialogWindowBase_dtor(CommonDialogWindowBase *self)

{
  ScrollModule *this_00;
  
                    /* try { // try from 004b962c to 004b9633 has its CatchHandler @ 004b9664 */
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 0x270), *(long **)(((unsigned char *)self) + 0x10),*(undefined8 *)(((unsigned char *)self) + 0x18),1);
  this_00 = (ScrollModule *)(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
  if (this_00 != (ScrollModule *)0x0) {
    ScrollModule_dtor(this_00);
    lift_delete(this_00);
    *(undefined8 *)(*(long *)(((unsigned char *)self) + 8) + 0x18) = 0;
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_dtor(0x3b960cUL, (void *)static_cast<void (*)(CommonDialogWindowBase *)>(&CommonDialogWindowBase_dtor));
