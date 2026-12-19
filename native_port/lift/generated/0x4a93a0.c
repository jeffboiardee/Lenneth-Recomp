#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reset @ 0x4a93a0

/* LiteDraw_reset() */

void __thiscall LiteDraw_reset(LiteDraw *self)

{
  long *plVar1;
  
  plVar1 = (long *)(*(long **)self);
  *(undefined8 *)self = 0;
  if (plVar1 == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x004a93bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar1 + 0x268), plVar1,1);
  return;
}


static lift_fn_register lift_reg_LiteDraw_reset(0x3a93a0UL, (void *)static_cast<void (*)(LiteDraw *)>(&LiteDraw_reset));
