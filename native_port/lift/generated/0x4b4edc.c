#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// attachPos @ 0x4b4edc

/* ScrollModule_attachPos(float) */

void __thiscall ScrollModule_attachPos(ScrollModule *self,float param_1)

{
  ScrollModule_forceScrollTop(self);
  ScrollModule_moveFunc(self,param_1);
  return;
}


static lift_fn_register lift_reg_ScrollModule_attachPos(0x3b4edcUL, (void *)static_cast<void (*)(ScrollModule *, float)>(&ScrollModule_attachPos));
