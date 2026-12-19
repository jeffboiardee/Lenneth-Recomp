#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// draw @ 0x40ffa0

/* ss_SsEffectRenderer_draw() */

void __thiscall ss_SsEffectRenderer_draw(SsEffectRenderer *self)

{
  long *plVar1;
  long lVar2;
  SsEffectRenderer *pSVar3;
  long lVar4;
  
  for (pSVar3 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)self) + 0x137ac8)); (void *)(((unsigned char *)self) + 0x137ac0) != (void *)pSVar3;
      pSVar3 = *(SsEffectRenderer **)(((unsigned char *)pSVar3) + 8)) {
    lVar2 = *(long *)(((unsigned char *)pSVar3) + 0x10);
    for (lVar4 = *(long *)(lVar2 + 0x28); lVar2 + 0x20 != lVar4; lVar4 = *(long *)(lVar4 + 8)) {
      plVar1 = (long *)(*(long **)(lVar4 + 0x10));
      if (((plVar1 != (long *)0x0) && ((char)plVar1[6] != '\0')) &&
         (0.0 < *(float *)((long)plVar1 + 0x3c))) {
        lift_icall((void *)(*plVar1 + 0x28), plVar1,self);
        lVar2 = *(long *)(((unsigned char *)pSVar3) + 0x10);
      }
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_draw(0x30ffa0UL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_draw));
