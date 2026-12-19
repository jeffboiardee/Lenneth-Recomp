#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisible @ 0x4a918c

/* FSprite_setVisible(bool) */

void __thiscall FSprite_setVisible(FSprite *self,bool param_1)

{
  long *plVar1;
  
  plVar1 = (long *)(*(long **)self);
  if (plVar1 == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x004a91a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar1 + 0x160), plVar1,param_1);
  return;
}


static lift_fn_register lift_reg_FSprite_setVisible(0x3a918cUL, (void *)static_cast<void (*)(FSprite *, bool)>(&FSprite_setVisible));
