#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuOption @ 0x42caa8

/* CMenuOption_dtor() */

void __thiscall CMenuOption_dtor(CMenuOption *self)

{
  undefined *puVar1;
  CSprSSBP *pCVar2;
  CSSBPManager *pCVar3;
  long lVar4;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3a80) + 0x10;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  lVar4 = 0;
  do {
    pCVar3 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
    if (pCVar3 == (CSSBPManager *)0x0) {
                    /* try { // try from 0042cae8 to 0042caef has its CatchHandler @ 0042cc58 */
      pCVar3 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042caf4 to 0042caf7 has its CatchHandler @ 0042cc44 */
      CSSBPManager_CSSBPManager(pCVar3);
      *(CSSBPManager **)puVar1 = pCVar3;
    }
                    /* try { // try from 0042cafc to 0042cb0f has its CatchHandler @ 0042cc58 */
    pCVar2 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar3,0);
    CSprSSBP_DestroySSAE(pCVar2,*(StInfoSSAE **)(((unsigned char *)self) + lVar4 + 0xf0));
    lVar4 = lVar4 + 8;
  } while (lVar4 != 0x58);
  if (*(long *)(((unsigned char *)self) + 0x148) != 0) {
    pCVar3 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
    if (pCVar3 == (CSSBPManager *)0x0) {
                    /* try { // try from 0042cb2c to 0042cb33 has its CatchHandler @ 0042cc40 */
      pCVar3 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042cb38 to 0042cb3b has its CatchHandler @ 0042cc34 */
      CSSBPManager_CSSBPManager(pCVar3);
      *(CSSBPManager **)puVar1 = pCVar3;
    }
                    /* try { // try from 0042cb40 to 0042cb53 has its CatchHandler @ 0042cc40 */
    pCVar2 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar3,0);
    CSprSSBP_DestroySSAE(pCVar2,*(StInfoSSAE **)(((unsigned char *)self) + 0x148));
  }
  if (*(long **)(((unsigned char *)self) + 0x160) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x160) + 8), *(long **)(((unsigned char *)self) + 0x160));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  if (*(long **)(((unsigned char *)self) + 0x168) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x168) + 8), *(long **)(((unsigned char *)self) + 0x168));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  if (*(long **)(((unsigned char *)self) + 0x170) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x170) + 8), *(long **)(((unsigned char *)self) + 0x170));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  if (*(long **)(((unsigned char *)self) + 0x180) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x180) + 8), *(long **)(((unsigned char *)self) + 0x180));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
  if (*(long **)(((unsigned char *)self) + 0x178) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x178) + 8), *(long **)(((unsigned char *)self) + 0x178));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  pCVar3 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
  if (pCVar3 == (CSSBPManager *)0x0) {
                    /* try { // try from 0042cbd4 to 0042cbdb has its CatchHandler @ 0042cc40 */
    pCVar3 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042cbe0 to 0042cbe3 has its CatchHandler @ 0042cc3c */
    CSSBPManager_CSSBPManager(pCVar3);
    *(CSSBPManager **)puVar1 = pCVar3;
  }
                    /* try { // try from 0042cbec to 0042cc03 has its CatchHandler @ 0042cc40 */
  CSSBPManager_DestroyGroup(pCVar3,*(int *)(((unsigned char *)self) + 0x60));
  pCVar3 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
  if (pCVar3 == (CSSBPManager *)0x0) {
    pCVar3 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042cc08 to 0042cc0b has its CatchHandler @ 0042cc38 */
    CSSBPManager_CSSBPManager(pCVar3);
    *(CSSBPManager **)puVar1 = pCVar3;
  }
                    /* try { // try from 0042cc14 to 0042cc1b has its CatchHandler @ 0042cc40 */
  CSSBPManager_DestroyGroup(pCVar3,*(int *)(((unsigned char *)self) + 0x60));
  CMenuBase_dtor((CMenuBase *)self);
  return;
}


static lift_fn_register lift_reg_CMenuOption_dtor(0x32caa8UL, (void *)static_cast<void (*)(CMenuOption *)>(&CMenuOption_dtor));
