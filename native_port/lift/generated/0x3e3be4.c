#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CSSBPManager @ 0x3e3be4

/* CSSBPManager_dtor() */

void __thiscall CSSBPManager_dtor(CSSBPManager *self)

{
  CSprSSBP *pCVar1;
  
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)self);
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)self = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 8));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x10));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x18));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x20));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x28));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x30));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x38));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x40));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x48));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x50));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  }
  pCVar1 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)self) + 0x58));
  if (pCVar1 != (CSprSSBP *)0x0) {
    CSprSSBP_dtor(pCVar1);
    lift_delete(pCVar1);
    *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  }
  *(undefined8 *)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_CSSBPManager_dtor(0x2e3be4UL, (void *)static_cast<void (*)(CSSBPManager *)>(&CSSBPManager_dtor));
