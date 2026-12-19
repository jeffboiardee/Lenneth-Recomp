#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisible @ 0x4cbb90

/* FrameWallNode_setVisible(bool) */

void __thiscall FrameWallNode_setVisible(FrameWallNode *self,bool param_1)

{
  long *plVar1;
  
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x2c0));
  if (plVar1 != (long *)0x0) {
    lift_icall((void *)(*plVar1 + 0x160), plVar1,param_1);
  }
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x2c8));
  if (plVar1 != (long *)0x0) {
    lift_icall((void *)(*plVar1 + 0x160), plVar1,param_1);
  }
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x2d0));
  if (plVar1 != (long *)0x0) {
    lift_icall((void *)(*plVar1 + 0x160), plVar1,param_1);
  }
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x2d8));
  if (plVar1 == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x004cbc08. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar1 + 0x160), plVar1,param_1);
  return;
}


static lift_fn_register lift_reg_FrameWallNode_setVisible(0x3cbb90UL, (void *)static_cast<void (*)(FrameWallNode *, bool)>(&FrameWallNode_setVisible));
