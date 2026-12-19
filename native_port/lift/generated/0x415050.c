#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x415050

/* ss_SsEffectFunctionExecuter_initializeParticle(SsEffectBehavior*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void ss_SsEffectFunctionExecuter_initializeParticle(SsEffectBehavior *param_1,SsEffectRenderEmitter *param_2,
               SsEffectRenderParticle *param_3)

{
  long *plVar2;
  long *plVar1;
  
  plVar1 = (long *)(*(long **)(((unsigned char *)param_1) + 8));
  if (plVar1 != *(long **)(((unsigned char *)param_1) + 0x10)) {
    do {
      plVar2 = (long *)(plVar1 + 1);
      lift_icall((void *)(**(long **)(&DAT_00b7c040 + (ulong)*(uint *)(*plVar1 + 8) * 8) + 0x20), *(long **)(&DAT_00b7c040 + (ulong)*(uint *)(*plVar1 + 8) * 8),*plVar1,param_2,
                 param_3);
      plVar1 = (long *)(plVar2);
    } while (plVar2 != *(long **)(((unsigned char *)param_1) + 0x10));
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectFunctionExecuter_initializeParticle(0x315050UL, (void *)static_cast<void (*)(SsEffectBehavior *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_SsEffectFunctionExecuter_initializeParticle));
