#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollModule @ 0x4b9534

/* CommonDialogWindowBase_setScrollModule(float, float, float, float, float) */

void __thiscall
CommonDialogWindowBase_setScrollModule(CommonDialogWindowBase *self,float param_1,float param_2,float param_3,float param_4,
          float param_5)

{
  ScrollModule *pSVar1;
  
  pSVar1 = (ScrollModule *)(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
  if (pSVar1 != (ScrollModule *)0x0) {
    ScrollModule_dtor(pSVar1);
    lift_delete(pSVar1);
    *(undefined8 *)(*(long *)(((unsigned char *)self) + 8) + 0x18) = 0;
  }
  pSVar1 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 004b9598 to 004b95af has its CatchHandler @ 004b95d8 */
  ScrollModule_ScrollModule(pSVar1,param_1,param_2,(int)param_3,param_4,param_5,(Node *)0x0);
  *(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18) = pSVar1;
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 8) + 0x20) = 0;
  return;
}

static lift_fn_register lift_reg_CommonDialogWindowBase_setScrollModule_3b9534(0x3b9534UL, (void *)static_cast<void (*)(CommonDialogWindowBase *, float, float, float, float, float)>(&CommonDialogWindowBase_setScrollModule));
