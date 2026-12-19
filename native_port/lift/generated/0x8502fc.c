#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeHashElement @ 0x8502fc

/* cocos2d_Scheduler_removeHashElement(cocos2d::_hashSelectorEntry*) */

void __thiscall cocos2d_Scheduler_removeHashElement(Scheduler *self,_hashSelectorEntry *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  Scheduler *pSVar3;
  long lVar4;
  undefined8 uVar5;
  Scheduler *pSVar6;
  
  cocos2d_ccArrayFree((_ccArray **)param_1);
  lVar2 = *(long *)(((unsigned char *)param_1) + 0x30);
  if ((lVar2 == 0) && (*(long *)(((unsigned char *)param_1) + 0x38) == 0)) {
    free((void *)**(undefined8 **)(*(long *)(((unsigned char *)self) + 0x30) + 0x28));
    free(*(void **)(*(long *)(((unsigned char *)self) + 0x30) + 0x28));
    *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
    goto LAB_00850428;
  }
  pSVar6 = (Scheduler *)(((unsigned char *)self) + 0x30);
  lVar4 = *(long *)(*(long *)((unsigned char *)pSVar6) + 0x28);
  if ((_hashSelectorEntry *)(*(long *)(lVar4 + 0x18) - *(long *)(lVar4 + 0x20)) == param_1) {
    *(long *)(lVar4 + 0x18) = *(long *)(lVar4 + 0x20) + lVar2;
    lVar2 = *(long *)(((unsigned char *)param_1) + 0x30);
    uVar5 = *(undefined8 *)(((unsigned char *)param_1) + 0x38);
    if (lVar2 == 0) goto LAB_00850374;
LAB_00850348:
    pSVar3 = (Scheduler *)(*(long *)(*(long *)(*(long *)((unsigned char *)pSVar6) + 0x28) + 0x20) + lVar2 + 0x10);
  }
  else {
    uVar5 = *(undefined8 *)(((unsigned char *)param_1) + 0x38);
    if (lVar2 != 0) goto LAB_00850348;
LAB_00850374:
    pSVar3 = (Scheduler *)(pSVar6);
  }
  *(undefined8 *)pSVar3 = uVar5;
  if (*(long *)(((unsigned char *)param_1) + 0x38) != 0) {
    *(undefined8 *)
     (*(long *)(*(long *)(*(long *)((unsigned char *)pSVar6) + 0x28) + 0x20) + *(long *)(((unsigned char *)param_1) + 0x38) + 8) =
         *(undefined8 *)(((unsigned char *)param_1) + 0x30);
  }
  lVar4 = (ulong)((int)(*(long **)(*(long *)((unsigned char *)pSVar6) + 0x28))[1] - 1U & *(uint *)(((unsigned char *)param_1) + 0x5c)) *
          0x10;
  lVar2 = **(long **)(*(long *)((unsigned char *)pSVar6) + 0x28) + lVar4;
  *(int *)(lVar2 + 8) = *(int *)(lVar2 + 8) + -1;
  puVar1 = (undefined8 *)(**(long **)(*(long *)((unsigned char *)pSVar6) + 0x28) + lVar4);
  if ((_hashSelectorEntry *)*(unsigned char *)puVar1 == ((unsigned char *)param_1) + 0x28) {
    *puVar1 = (undefined8)(*(undefined8 *)(((unsigned char *)param_1) + 0x48));
  }
  if (*(long *)(((unsigned char *)param_1) + 0x40) != 0) {
    *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0x40) + 0x20) = *(undefined8 *)(((unsigned char *)param_1) + 0x48);
  }
  if (*(long *)(((unsigned char *)param_1) + 0x48) != 0) {
    *(undefined8 *)(*(long *)(((unsigned char *)param_1) + 0x48) + 0x18) = *(undefined8 *)(((unsigned char *)param_1) + 0x40);
  }
  *(int *)(*(long *)(*(long *)((unsigned char *)pSVar6) + 0x28) + 0x10) =
       *(int *)(*(long *)(*(long *)((unsigned char *)pSVar6) + 0x28) + 0x10) + -1;
LAB_00850428:
  free(param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_removeHashElement(0x7502fcUL, (void *)static_cast<void (*)(Scheduler *, _hashSelectorEntry *)>(&cocos2d_Scheduler_removeHashElement));
