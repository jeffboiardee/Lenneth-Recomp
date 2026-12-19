#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampData @ 0x469018

/* CMenuCampData_CMenuCampData(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampData_CMenuCampData(CMenuCampData *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  undefined4 uVar2;
  CSprSSBP *this_00;
  CMenuCampData *pCVar3;
  StInfoSSAE *pSVar4;
  CSSBPManager *pCVar5;
  float fVar6;
  
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc3c08, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x19;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 00469048 to 00469083 has its CatchHandler @ 00469244 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Data");
  pCVar3 = (CMenuCampData *)(((unsigned char *)self) + 0x80);
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)pCVar3 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar5 == (CSSBPManager *)0x0) {
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00469088 to 0046908b has its CatchHandler @ 00469230 */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar1 = pCVar5;
  }
                    /* try { // try from 00469090 to 004690ab has its CatchHandler @ 00469244 */
  uVar2 = (decltype(uVar2))CSSBPManager_CreateGroup(pCVar5);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar2;
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
  if (pCVar5 == (CSSBPManager *)0x0) {
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004690b0 to 004690b3 has its CatchHandler @ 0046922c */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar1 = pCVar5;
  }
                    /* try { // try from 004690b8 to 004690df has its CatchHandler @ 00469244 */
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar5,0);
  CSprSSBP_AutoBindAnimationFromTbl(this_00,(StSSAETbl *)lift_load(&PTR_CMenuCampDataPosTbl_00bc4230, 0, 8),(StInfoSSAE **)pCVar3,5,
             (void *)0x0,(StAutoBindOption *)0x0);
  pSVar4 = (StInfoSSAE *)(*(StInfoSSAE **)pCVar3);
  if (pSVar4 != (StInfoSSAE *)0x0) {
                    /* try { // try from 004690ec to 00469203 has its CatchHandler @ 00469248 */
    CSprSSBP_StInfoSSAE_SetGroup(pSVar4,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(pSVar4,0x2711);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar4,1,false);
    *(undefined2 *)(((unsigned char *)pSVar4) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar4,0x2788);
  }
  pSVar4 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x88));
  if (pSVar4 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar4,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(pSVar4,0x2711);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar4,1,false);
    *(undefined2 *)(((unsigned char *)pSVar4) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar4,0x2788);
  }
  pSVar4 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x90));
  if (pSVar4 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar4,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(pSVar4,0x2711);
  }
  pSVar4 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x98));
  if (pSVar4 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar4,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(pSVar4,0x2711);
  }
  pSVar4 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0));
  if (pSVar4 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(pSVar4,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(pSVar4,0x2711);
    fVar6 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
    CSprSSBP_StInfoSSAE_SetPos(pSVar4,fVar6,40.0);
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar4,1,false);
    *(undefined2 *)(((unsigned char *)pSVar4) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetPrio(pSVar4,0x2788);
  }
                    /* try { // try from 00469208 to 0046920f has its CatchHandler @ 00469240 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x277b);
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuCampData_CMenuCampData(0x369018UL, (void *)static_cast<void (*)(CMenuCampData *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampData_CMenuCampData));
