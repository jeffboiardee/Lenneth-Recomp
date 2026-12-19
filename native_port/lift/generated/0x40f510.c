#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// genarate @ 0x40f510

/* ss_SsEffectRenderParticle_genarate(SsEffectRenderer*) */

undefined8 __thiscall
ss_SsEffectRenderParticle_genarate(SsEffectRenderParticle *self,SsEffectRenderer *param_1)

{
  long *plVar1;
  long lVar2;
  SsEffectNode *pSVar3;
  
  if ((((unsigned char *)self)[0x31] != (unsigned char)0x0) && (((unsigned char *)self)[0x32] == (unsigned char)0x0)) {
    lVar2 = *(long *)(((unsigned char *)self) + 0x58);
    if ((lVar2 == 0) ||
       (pSVar3 = *(SsEffectNode **)(*(long *)(((unsigned char *)self) + 0x28) + 0x10), pSVar3 == (SsEffectNode *)0x0))
    {
LAB_0040f5d8:
      *(unsigned char *)((char *)((unsigned char *)self) + 0x32) = 0x1;
      return 1;
    }
    do {
      plVar1 = (long *)SsEffectRenderer_CreateAtom(param_1,*(uint *)(lVar2 + 0x48),(SsEffectRenderAtom *)self,pSVar3)
      ;
      if (plVar1 == (long *)0x0) {
        return 0;
      }
      pSVar3 = (SsEffectNode *)(*(SsEffectNode **)(((unsigned char *)pSVar3) + 0x20));
      lift_icall((void *)(*plVar1 + 0x10), (void *)plVar1);
      lift_icall((void *)(*plVar1 + 0x20), *(undefined4 *)(((unsigned char *)param_1) + 0x137a84),plVar1);
      lift_icall((void *)(*plVar1 + 0x18), plVar1,param_1);
      if (pSVar3 == (SsEffectNode *)0x0) goto LAB_0040f5d8;
      lVar2 = *(long *)(((unsigned char *)self) + 0x58);
    } while (lVar2 != 0);
  }
  return 1;
}


static lift_fn_register lift_reg_ss_SsEffectRenderParticle_genarate(0x30f510UL, (void *)static_cast<undefined8 (*)(SsEffectRenderParticle *, SsEffectRenderer *)>(&ss_SsEffectRenderParticle_genarate));
