#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Initialize @ 0x40f4b4

/* ss_SsEffectRenderParticle_Initialize() */

void __thiscall ss_SsEffectRenderParticle_Initialize(SsEffectRenderParticle *self)

{
  SsEffectBehavior *pSVar1;
  SsEffectRenderEmitter *pSVar2;
  unsigned char SVar3;
  
  if (((unsigned char *)self)[0x31] == (unsigned char)0x0) {
    pSVar2 = (SsEffectRenderEmitter *)(*(SsEffectRenderEmitter **)(((unsigned char *)self) + 0x20));
    *(SsEffectRenderEmitter **)(((unsigned char *)self) + 0x58) = pSVar2;
    *(SsEffectRenderEmitter **)(((unsigned char *)self) + 0x48) = (SsEffectRenderEmitter *)(((unsigned char *)pSVar2) + 0x50);
    if (*(long *)(((unsigned char *)pSVar2) + 0x28) == 0) {
      *(undefined4 *)(((unsigned char *)self) + 0x3c) = 0;
      SVar3 = (unsigned char)0x0;
      goto LAB_0040f4f8;
    }
    pSVar1 = (SsEffectBehavior *)(*(long *)(((unsigned char *)pSVar2) + 0x28) + 0x38);
    *(SsEffectBehavior **)(((unsigned char *)self) + 0x60) = pSVar1;
    SsEffectFunctionExecuter_initializeParticle(pSVar1,pSVar2,self);
  }
  SVar3 = (unsigned char)0x1;
LAB_0040f4f8:
  ((unsigned char *)self)[0x31] = SVar3;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderParticle_Initialize(0x30f4b4UL, (void *)static_cast<void (*)(SsEffectRenderParticle *)>(&ss_SsEffectRenderParticle_Initialize));
