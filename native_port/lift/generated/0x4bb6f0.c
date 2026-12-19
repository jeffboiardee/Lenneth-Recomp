#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CommonDialogButtons @ 0x4bb6f0

/* CommonDialogButtons_dtor() */

void __thiscall CommonDialogButtons_dtor(CommonDialogButtons *self)

{
  undefined *puVar1;
  void *pvVar2;
  CSprSSBP *pCVar3;
  CommonDialogButtons *pCVar4;
  CSSBPManager *this_00;
  long lVar5;
  ulong uVar6;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar4 = (CommonDialogButtons *)(((unsigned char *)self) + 0x10);
  pvVar2 = *(void **)pCVar4;
  if (*(void **)(((unsigned char *)self) + 0x18) != pvVar2) {
    lVar5 = 0;
    uVar6 = 0;
    do {
      if (*(char *)((long)pvVar2 + lVar5 + 0x15) == '\0') {
                    /* try { // try from 004bb738 to 004bb773 has its CatchHandler @ 004bb7fc */
        CSprSSBP_DestroySSAE(*(CSprSSBP **)(((unsigned char *)self) + 8),*(StInfoSSAE **)((long)pvVar2 + lVar5));
      }
      else {
        this_00 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
        if (this_00 == (CSSBPManager *)0x0) {
          this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004bb778 to 004bb77b has its CatchHandler @ 004bb7ec */
          CSSBPManager_CSSBPManager(this_00);
          *(CSSBPManager **)puVar1 = this_00;
        }
                    /* try { // try from 004bb780 to 004bb797 has its CatchHandler @ 004bb7fc */
        pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(this_00,5, 5);
        CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(*(long *)((unsigned char *)pCVar4) + lVar5));
      }
      pvVar2 = *(void **)(((unsigned char *)self) + 0x10);
      uVar6 = uVar6 + 1;
      lVar5 = lVar5 + 0x20;
    } while (uVar6 < (ulong)(*(long *)(((unsigned char *)self) + 0x18) - (long)pvVar2 >> 5));
  }
  pCVar3 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 8));
  if (pCVar3 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar3);
    lift_delete(pCVar3);
    pvVar2 = *(void **)pCVar4;
  }
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  if (pvVar2 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 0x18) = pvVar2;
  lift_delete(pvVar2);
  return;
}


static lift_fn_register lift_reg_CommonDialogButtons_dtor(0x3bb6f0UL, (void *)static_cast<void (*)(CommonDialogButtons *)>(&CommonDialogButtons_dtor));
