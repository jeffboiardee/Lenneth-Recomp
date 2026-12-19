#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectRenderer @ 0x410044

/* ss_SsEffectRenderer_dtor() */

void __thiscall ss_SsEffectRenderer_dtor(SsEffectRenderer *self)

{
  SsEffectRenderer *pSVar1;
  long *plVar2;
  void *pvVar3;
  SsEffectRenderer *pSVar4;
  long lVar5;
  SsEffectRenderer *pSVar6;
  SsEffectRenderer *pSVar7;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1220) + 0x10;
  ss_SsEffectRenderer_clearUpdateList(self);
  plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x137a70));
  if (plVar2 != (long *)0x0) {
    lift_icall((void *)(*plVar2 + 8), (void *)plVar2);
  }
  *(undefined8 *)(((unsigned char *)self) + 0x137a70) = 0;
  if (*(long *)(((unsigned char *)self) + 0x137ad0) != 0) {
    lVar5 = *(long *)(((unsigned char *)self) + 0x137ac0);
    pSVar4 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)self) + 0x137ac8));
    *(undefined8 *)(*(long *)((unsigned char *)pSVar4) + 8) = *(undefined8 *)(lVar5 + 8);
    **(undefined8 **)(lVar5 + 8) = *(undefined8 *)pSVar4;
    *(undefined8 *)(((unsigned char *)self) + 0x137ad0) = 0;
    while ((unsigned char *)pSVar4 != ((unsigned char *)self) + 0x137ac0) {
      pSVar6 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)pSVar4) + 8));
      lift_delete(pSVar4);
      pSVar4 = (SsEffectRenderer *)(pSVar6);
    }
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x137aa8);
  if (pvVar3 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x137ab0) = pvVar3;
    lift_delete(pvVar3);
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x137a90);
  if (pvVar3 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x137a98) = pvVar3;
    lift_delete(pvVar3);
  }
  pSVar4 = (SsEffectRenderer *)(((unsigned char *)self) + 0x137a60);
  do {
    pSVar6 = (SsEffectRenderer *)(((unsigned char *)pSVar4) + -0x38);
    if (*(long *)(((unsigned char *)pSVar4) + -8) != 0) {
      lVar5 = *(long *)(((unsigned char *)pSVar4) + -0x18);
      pSVar1 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)pSVar4) + -0x10));
      *(undefined8 *)(*(long *)((unsigned char *)pSVar1) + 8) = *(undefined8 *)(lVar5 + 8);
      **(undefined8 **)(lVar5 + 8) = *(undefined8 *)pSVar1;
      *(undefined8 *)(((unsigned char *)pSVar4) + -8) = 0;
      while ((unsigned char *)pSVar1 != ((unsigned char *)pSVar4) + -0x18) {
        pSVar7 = (SsEffectRenderer *)(*(SsEffectRenderer **)(((unsigned char *)pSVar1) + 8));
        lift_delete(pSVar1);
        pSVar1 = (SsEffectRenderer *)(pSVar7);
      }
    }
    pSVar4 = (SsEffectRenderer *)(pSVar6);
  } while ((unsigned char *)pSVar6 != ((unsigned char *)self) + 0x134228);
  pSVar4 = (SsEffectRenderer *)(((unsigned char *)self) + 0x44028);
  lVar5 = -0x44110;
  do {
    ss_SsEffectRenderEmitter_dtor((SsEffectRenderEmitter *)pSVar4);
    lVar5 = lVar5 + 0x110;
    pSVar4 = (SsEffectRenderer *)(((unsigned char *)pSVar4) + -0x110);
  } while (lVar5 != 0);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_dtor(0x310044UL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_dtor));
