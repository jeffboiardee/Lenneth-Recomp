#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// findBatchList @ 0x40ec28

/* ss_SsEffectRenderer_findBatchList(SsEffectNode*) */

SsEffectRenderer * __thiscall
ss_SsEffectRenderer_findBatchList(SsEffectRenderer *self,SsEffectNode *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0x137a68);
  if (iVar1 < 0x100) {
    *(int *)(((unsigned char *)self) + 0x137a68) = iVar1 + 1;
    *(SsEffectNode **)(((unsigned char *)self) + (long)iVar1 * 0x38 + 0x134238) = param_1;
    return (SsEffectRenderer *)(((unsigned char *)self) + (long)iVar1 * 0x38 + 0x134228);
  }
  return (SsEffectRenderer *)0x0;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_findBatchList(0x30ec28UL, (void *)static_cast<SsEffectRenderer * (*)(SsEffectRenderer *, SsEffectNode *)>(&ss_SsEffectRenderer_findBatchList));
