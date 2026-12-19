#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// findBatchListSub @ 0x40ebe4

/* ss_SsEffectRenderer_findBatchListSub(SsEffectNode*) */

long __thiscall ss_SsEffectRenderer_findBatchListSub(SsEffectRenderer *self,SsEffectNode *param_1)

{
  SsEffectRenderer *pSVar1;
  
  pSVar1 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)self) + 0x137ac8));
  while( true ) {
    if ((void *)(((unsigned char *)self) + 0x137ac0) == (void *)pSVar1) {
      return 0;
    }
    if (*(SsEffectNode **)(*(long *)(((unsigned char *)pSVar1) + 0x10) + 0x10) == param_1) break;
    pSVar1 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)pSVar1) + 8));
  }
  return *(long *)(((unsigned char *)pSVar1) + 0x10);
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_findBatchListSub(0x30ebe4UL, (void *)static_cast<long (*)(SsEffectRenderer *, SsEffectNode *)>(&ss_SsEffectRenderer_findBatchListSub));
