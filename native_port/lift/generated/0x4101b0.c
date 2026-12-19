#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearUpdateList @ 0x4101b0

/* ss_SsEffectRenderer_clearUpdateList() */

void __thiscall ss_SsEffectRenderer_clearUpdateList(SsEffectRenderer *self)

{
  long lVar1;
  long *plVar2;
  long lVar3;
  SsEffectRenderer *pSVar4;
  SsEffectRenderer *pSVar5;
  long *plVar6;
  
  pSVar5 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)self) + 0x137ac8));
  *(undefined8 *)(((unsigned char *)self) + 0x137a60) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x137a68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x137a98) = *(undefined8 *)(((unsigned char *)self) + 0x137a90);
  *(undefined8 *)(((unsigned char *)self) + 0x137ab0) = *(undefined8 *)(((unsigned char *)self) + 0x137aa8);
  for (; (void *)(((unsigned char *)self) + 0x137ac0) != (void *)pSVar5; pSVar5 = *(SsEffectRenderer **)(((unsigned char *)pSVar5) + 8)) {
    lVar3 = *(long *)(((unsigned char *)pSVar5) + 0x10);
    if (*(long *)(lVar3 + 0x30) != 0) {
      lVar1 = *(long *)(lVar3 + 0x20);
      plVar2 = (long *)(*(long **)(lVar3 + 0x28));
      *(undefined8 *)(*plVar2 + 8) = *(undefined8 *)(lVar1 + 8);
      **(long **)(lVar1 + 8) = *plVar2;
      *(undefined8 *)(lVar3 + 0x30) = 0;
      while (plVar2 != (long *)(lVar3 + 0x20)) {
        plVar6 = (long *)plVar2[1];
        lift_delete(plVar2);
        plVar2 = (long *)(plVar6);
      }
    }
  }
  if (*(long *)(((unsigned char *)self) + 0x137ad0) != 0) {
    lVar3 = *(long *)(((unsigned char *)self) + 0x137ac0);
    pSVar5 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)self) + 0x137ac8));
    *(undefined8 *)(*(long *)((unsigned char *)pSVar5) + 8) = *(undefined8 *)(lVar3 + 8);
    **(undefined8 **)(lVar3 + 8) = *(undefined8 *)pSVar5;
    *(undefined8 *)(((unsigned char *)self) + 0x137ad0) = 0;
    while ((unsigned char *)pSVar5 != ((unsigned char *)self) + 0x137ac0) {
      pSVar4 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)pSVar5) + 8));
      lift_delete(pSVar5);
      pSVar5 = (SsEffectRenderer *)(pSVar4);
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_clearUpdateList(0x3101b0UL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_clearUpdateList));
