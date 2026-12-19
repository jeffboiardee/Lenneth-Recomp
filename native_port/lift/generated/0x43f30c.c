#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuTitle @ 0x43f30c

/* CMenuTitle_dtor() */

void __thiscall CMenuTitle_dtor(CMenuTitle *self)

{
  undefined *puVar1;
  undefined *puVar2;
  CSprSSBP *pCVar3;
  CSSBPManager *pCVar4;
  CVPDataBase *pCVar5;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc5380) + 0x10;
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar4 == (CSSBPManager *)0x0) {
                    /* try { // try from 0043f340 to 0043f347 has its CatchHandler @ 0043f6bc */
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f34c to 0043f34f has its CatchHandler @ 0043f6a8 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f354 to 0043f377 has its CatchHandler @ 0043f6bc */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,1);
  CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(((unsigned char *)self) + 0x118));
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f37c to 0043f37f has its CatchHandler @ 0043f6a8 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f384 to 0043f3a7 has its CatchHandler @ 0043f6bc */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,1);
  CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(((unsigned char *)self) + 0x120));
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f3ac to 0043f3af has its CatchHandler @ 0043f6a8 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f3b4 to 0043f3d7 has its CatchHandler @ 0043f6bc */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,1);
  CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(((unsigned char *)self) + 0x128));
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f3dc to 0043f3df has its CatchHandler @ 0043f6a8 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f3e4 to 0043f407 has its CatchHandler @ 0043f6bc */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,1);
  CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(((unsigned char *)self) + 0x130));
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f40c to 0043f40f has its CatchHandler @ 0043f6a8 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f414 to 0043f437 has its CatchHandler @ 0043f6bc */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,1);
  CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(((unsigned char *)self) + 0x138));
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f43c to 0043f43f has its CatchHandler @ 0043f6a8 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f444 to 0043f467 has its CatchHandler @ 0043f6bc */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,1);
  CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(((unsigned char *)self) + 0x140));
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f46c to 0043f46f has its CatchHandler @ 0043f6a8 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f474 to 0043f497 has its CatchHandler @ 0043f6bc */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,1);
  CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(((unsigned char *)self) + 0x148));
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f49c to 0043f49f has its CatchHandler @ 0043f6a8 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f4a4 to 0043f4b7 has its CatchHandler @ 0043f6bc */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,1);
  CSprSSBP_DestroySSAE(pCVar3,*(StInfoSSAE **)(((unsigned char *)self) + 0x150));
  if (*(long **)(((unsigned char *)self) + 0x68) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x68) + 8), *(long **)(((unsigned char *)self) + 0x68));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  if (*(long **)(((unsigned char *)self) + 0x70) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x70) + 8), *(long **)(((unsigned char *)self) + 0x70));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  if (*(long **)(((unsigned char *)self) + 0x78) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x78) + 8), *(long **)(((unsigned char *)self) + 0x78));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  if (*(long **)(((unsigned char *)self) + 0x80) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x80) + 8), *(long **)(((unsigned char *)self) + 0x80));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  if (*(long **)(((unsigned char *)self) + 0x88) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x88) + 8), *(long **)(((unsigned char *)self) + 0x88));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  if (*(long **)(((unsigned char *)self) + 0x90) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x90) + 8), *(long **)(((unsigned char *)self) + 0x90));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  if (*(long **)(((unsigned char *)self) + 0x98) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x98) + 8), *(long **)(((unsigned char *)self) + 0x98));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  if (*(long **)(((unsigned char *)self) + 0xa0) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xa0) + 8), *(long **)(((unsigned char *)self) + 0xa0));
  }
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  if (*(long **)(((unsigned char *)self) + 0xa8) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xa8) + 8), *(long **)(((unsigned char *)self) + 0xa8));
  }
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  if (*(long **)(((unsigned char *)self) + 0xb0) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xb0) + 8), *(long **)(((unsigned char *)self) + 0xb0));
  }
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
                    /* try { // try from 0043f5b0 to 0043f5b7 has its CatchHandler @ 0043f6b8 */
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f5bc to 0043f5bf has its CatchHandler @ 0043f6a4 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f5c4 to 0043f5e7 has its CatchHandler @ 0043f6b8 */
  CSSBPManager_UnLoadSSBP(pCVar4,1);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar5 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar5 == (CVPDataBase *)0x0) {
    pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f5ec to 0043f5ef has its CatchHandler @ 0043f6a0 */
    CVPDataBase_CVPDataBase(pCVar5);
    *(CVPDataBase **)puVar1 = pCVar5;
  }
                    /* try { // try from 0043f5f4 to 0043f60f has its CatchHandler @ 0043f6b8 */
  CVPDataBase_SetTitleScreen(pCVar5,false);
  if (*(long *)puVar1 == 0) {
    pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f614 to 0043f617 has its CatchHandler @ 0043f69c */
    CVPDataBase_CVPDataBase(pCVar5);
    *(CVPDataBase **)puVar1 = pCVar5;
  }
                    /* try { // try from 0043f61c to 0043f63f has its CatchHandler @ 0043f6b8 */
  CVPDataBase_setBackGroundAlpha(0.0);
  Lib_GameManager_setGameViewMode(0);
  if (*(long *)puVar1 == 0) {
    pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f644 to 0043f647 has its CatchHandler @ 0043f698 */
    CVPDataBase_CVPDataBase(pCVar5);
    *(CVPDataBase **)puVar1 = pCVar5;
  }
                    /* try { // try from 0043f64c to 0043f663 has its CatchHandler @ 0043f6b8 */
  CVPDataBase_removeCommonBackScreen();
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar4 == (CSSBPManager *)0x0) {
    pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f668 to 0043f66b has its CatchHandler @ 0043f694 */
    CSSBPManager_CSSBPManager(pCVar4);
    *(CSSBPManager **)puVar2 = pCVar4;
  }
                    /* try { // try from 0043f674 to 0043f67f has its CatchHandler @ 0043f6b8 */
  CSSBPManager_DestroyGroup(pCVar4,*(int *)(((unsigned char *)self) + 0x60));
  LiteDrawScreenFill_term();
  CMenuBase_dtor((CMenuBase *)self);
  return;
}


static lift_fn_register lift_reg_CMenuTitle_dtor(0x33f30cUL, (void *)static_cast<void (*)(CMenuTitle *)>(&CMenuTitle_dtor));
