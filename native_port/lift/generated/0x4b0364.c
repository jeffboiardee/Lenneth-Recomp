#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reset @ 0x4b0364

/* WindowManager_WindowFace_reset() */

void __thiscall WindowManager_WindowFace_reset(WindowFace *self)

{
  long *plVar1;
  
  plVar1 = (long *)(*(long **)self);
  if (plVar1 != (long *)0x0) {
    *(undefined4 *)(((unsigned char *)self) + 8) = 0;
    lift_icall((void *)(*plVar1 + 0x268), plVar1,1);
    *(undefined8 *)self = 0;
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_WindowFace_reset(0x3b0364UL, (void *)static_cast<void (*)(WindowFace *)>(&WindowManager_WindowFace_reset));
