#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~LiteDraw @ 0x4aa068

/* LiteDraw_dtor() */

void __thiscall LiteDraw_dtor(LiteDraw *self)

{
  long *plVar1;
  
  plVar1 = (long *)(*(long **)self);
  *(undefined8 *)self = 0;
  if (plVar1 != (long *)0x0) {
                    /* try { // try from 004aa088 to 004aa08f has its CatchHandler @ 004aa098 */
    lift_icall((void *)(*plVar1 + 0x268), plVar1,1);
  }
  return;
}


static lift_fn_register lift_reg_LiteDraw_dtor(0x3aa068UL, (void *)static_cast<void (*)(LiteDraw *)>(&LiteDraw_dtor));
