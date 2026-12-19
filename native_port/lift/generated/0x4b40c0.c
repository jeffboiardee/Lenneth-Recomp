#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ScrollModule @ 0x4b40c0

/* ScrollModule_dtor() */

void __thiscall ScrollModule_dtor(ScrollModule *self)

{
  void *pvVar1;
  ScrollModule *pSVar2;
  FSprite *pFVar3;
  void *pvVar4;
  
  pSVar2 = (ScrollModule *)(((unsigned char *)self) + 0x98);
                    /* try { // try from 004b40d8 to 004b40f3 has its CatchHandler @ 004b4230 */
  cocos2d_Ref_retain(*(Ref **)pSVar2);
  lift_icall((void *)(**(long **)((unsigned char *)pSVar2) + 0x260), *(long **)((unsigned char *)pSVar2));
  forceDeleteCocosNode<ScissorNode>((ScissorNode **)pSVar2);
  pFVar3 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 8));
  if (pFVar3 != (FSprite *)0x0) {
    FSprite_dtor(pFVar3);
    lift_delete(pFVar3);
  }
  pFVar3 = (FSprite *)(*(FSprite **)self);
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  if (pFVar3 != (FSprite *)0x0) {
    FSprite_dtor(pFVar3);
    lift_delete(pFVar3);
  }
  pFVar3 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 0x10));
  *(undefined8 *)self = 0;
  if (pFVar3 != (FSprite *)0x0) {
    FSprite_dtor(pFVar3);
    lift_delete(pFVar3);
  }
  pFVar3 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 0x20));
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  if (pFVar3 != (FSprite *)0x0) {
    FSprite_dtor(pFVar3);
    lift_delete(pFVar3);
  }
  pFVar3 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 0x28));
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  if (pFVar3 != (FSprite *)0x0) {
    FSprite_dtor(pFVar3);
    lift_delete(pFVar3);
  }
  pFVar3 = (FSprite *)(*(FSprite **)(((unsigned char *)self) + 0x18));
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  if (pFVar3 != (FSprite *)0x0) {
    FSprite_dtor(pFVar3);
    lift_delete(pFVar3);
  }
  pvVar4 = *(void **)(((unsigned char *)self) + 0xa0);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  if (pvVar4 != (void *)0x0) {
    pvVar1 = *(void **)((long)pvVar4 + 8);
    *(void **)((long)pvVar4 + 0x10) = pvVar1;
    if (pvVar1 != (void *)0x0) {
      *(void **)((long)pvVar4 + 0x10) = pvVar1;
      lift_delete(pvVar1);
    }
    lift_delete(pvVar4);
  }
  pvVar4 = *(void **)(((unsigned char *)self) + 0x60);
  pvVar1 = *(void **)(((unsigned char *)self) + 0x78);
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = *(undefined8 *)(((unsigned char *)self) + 0x48);
  *(void **)(((unsigned char *)self) + 0x68) = pvVar4;
  *(void **)(((unsigned char *)self) + 0x80) = pvVar1;
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x80) = pvVar1;
    lift_delete(pvVar1);
    pvVar4 = *(void **)(((unsigned char *)self) + 0x60);
  }
  if (pvVar4 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x68) = pvVar4;
    lift_delete(pvVar4);
  }
  pvVar4 = *(void **)(((unsigned char *)self) + 0x48);
  if (pvVar4 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x50) = pvVar4;
    lift_delete(pvVar4);
  }
  pvVar4 = *(void **)(((unsigned char *)self) + 0x30);
  if (pvVar4 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 0x38) = pvVar4;
  lift_delete(pvVar4);
  return;
}


static lift_fn_register lift_reg_ScrollModule_dtor(0x3b40c0UL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_dtor));
