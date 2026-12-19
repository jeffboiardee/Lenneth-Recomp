#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AutoBindAnimationFromTbl @ 0x3e56bc

/* CSprSSBP_AutoBindAnimationFromTbl(StSSAETbl const*, CSprSSBP::StInfoSSAE**, int, void*,
   CSprSSBP::StAutoBindOption const*) */

void __thiscall
CSprSSBP_AutoBindAnimationFromTbl(CSprSSBP *self,StSSAETbl *param_1,StInfoSSAE **param_2,int param_3,void *param_4,
          StAutoBindOption *param_5)

{
  void *pvVar1;
  
  if (param_4 == (void *)0x0) {
    pvVar1 = (void *)0x0;
  }
  else {
    /* NOTE: hand-fixed: param_4 is the ScrollModule receiver. */
    pvVar1 = (void *)ScrollModule_getClipNode((ScrollModule *)param_4);
  }
  CSprSSBP_AutoBindAnimationFromTbl(self,param_1,param_2,param_3,param_5,pvVar1);
  return;
}


static lift_fn_register lift_reg_CSprSSBP_AutoBindAnimationFromTbl(0x2e56bcUL, (void *)static_cast<void (*)(CSprSSBP *, StSSAETbl *, StInfoSSAE **, int, void *, StAutoBindOption *)>(&CSprSSBP_AutoBindAnimationFromTbl));
