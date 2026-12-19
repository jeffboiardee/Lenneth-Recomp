#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalize @ 0x414f88

/* ss_SsEffectFunctionExecuter_initalize(SsEffectBehavior*, SsEffectRenderEmitter*) */

void ss_SsEffectFunctionExecuter_initalize(SsEffectBehavior *param_1,SsEffectRenderEmitter *param_2)

{
  long *plVar2;
  long *plVar1;
  
  plVar1 = (long *)(*(long **)(((unsigned char *)param_1) + 8));
  if (plVar1 != *(long **)(((unsigned char *)param_1) + 0x10)) {
    do {
      plVar2 = (long *)(plVar1 + 1);
      lift_icall((void *)(**(long **)(&DAT_00b7c040 + (ulong)*(uint *)(*plVar1 + 8) * 8) + 0x10), *(long **)(&DAT_00b7c040 + (ulong)*(uint *)(*plVar1 + 8) * 8),*plVar1,param_2);
      plVar1 = (long *)(plVar2);
    } while (plVar2 != *(long **)(((unsigned char *)param_1) + 0x10));
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectFunctionExecuter_initalize(0x314f88UL, (void *)static_cast<void (*)(SsEffectBehavior *, SsEffectRenderEmitter *)>(&ss_SsEffectFunctionExecuter_initalize));
