#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unvisibleImage @ 0x4ae340

/* WindowManager_PARTS_DATA_unvisibleImage() */

void __thiscall WindowManager_PARTS_DATA_unvisibleImage(PARTS_DATA *self)

{
  long *plVar1;
  
  plVar1 = (long *)(*(long **)self);
  if (plVar1 == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x004ae354. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
  return;
}


static lift_fn_register lift_reg_WindowManager_PARTS_DATA_unvisibleImage(0x3ae340UL, (void *)static_cast<void (*)(PARTS_DATA *)>(&WindowManager_PARTS_DATA_unvisibleImage));
