#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~OnceDrawNode @ 0x4a9338

/* OnceDrawNode_dtor() */

void __thiscall OnceDrawNode_dtor(OnceDrawNode *self)

{
  long *plVar1;
  long *plVar2;
  
  plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x430));
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3910) + 0x10;
  if ((plVar2 != (long *)0x0) && (plVar1 = (long *)*plVar2, plVar1 != (long *)0x0)) {
    *plVar2 = 0;
                    /* try { // try from 004a9374 to 004a937b has its CatchHandler @ 004a938c */
    lift_icall((void *)(*plVar1 + 0x268), plVar1,1);
  }
  cocos2d_DrawNode_dtor((DrawNode *)self);
  return;
}


static lift_fn_register lift_reg_OnceDrawNode_dtor(0x3a9338UL, (void *)static_cast<void (*)(OnceDrawNode *)>(&OnceDrawNode_dtor));
