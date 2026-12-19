#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reCheckMode @ 0x43fc40

/* CMenuTitle_reCheckMode() */

void __thiscall CMenuTitle_reCheckMode(CMenuTitle *self)

{
  long lVar1;
  undefined *puVar2;
  ulong uVar3;
  CSprSSBP *pCVar4;
  int iVar5;
  CVPDataBase *pCVar6;
  CSSBPManager *pCVar7;
  StSSAETbl *pSVar8;
  StInfoSSAE *pSVar9;
  undefined8 local_50;
  long local_48;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043fc84 to 0043fc87 has its CatchHandler @ 00440074 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar2 = pCVar6;
  }
  uVar3 = (decltype(uVar3))CVPDataBase_IsSaveDataExist(pCVar6);
  if ((uVar3 & 1) == 0) {
    iVar5 = 0;
  }
  else {
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
    if (pCVar6 == (CVPDataBase *)0x0) {
      pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043fcac to 0043fcaf has its CatchHandler @ 00440070 */
      CVPDataBase_CVPDataBase(pCVar6);
      *(CVPDataBase **)puVar2 = pCVar6;
    }
    uVar3 = (decltype(uVar3))CVPDataBase_IsCeraficGateEnable(pCVar6);
    iVar5 = 1;
    if ((uVar3 & 1) != 0) {
      iVar5 = 2;
    }
  }
  if (*(int *)(((unsigned char *)self) + 0x10c) != iVar5) {
    *(int *)(((unsigned char *)self) + 0x10c) = iVar5;
    puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043fcfc to 0043fcff has its CatchHandler @ 00440078 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_DestroySSAE(pCVar4,*(StInfoSSAE **)(((unsigned char *)self) + 0x118));
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043fd2c to 0043fd2f has its CatchHandler @ 00440078 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_DestroySSAE(pCVar4,*(StInfoSSAE **)(((unsigned char *)self) + 0x120));
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043fd5c to 0043fd5f has its CatchHandler @ 00440078 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_DestroySSAE(pCVar4,*(StInfoSSAE **)(((unsigned char *)self) + 0x128));
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043fd8c to 0043fd8f has its CatchHandler @ 00440078 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_DestroySSAE(pCVar4,*(StInfoSSAE **)(((unsigned char *)self) + 0x130));
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043fdbc to 0043fdbf has its CatchHandler @ 00440078 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_DestroySSAE(pCVar4,*(StInfoSSAE **)(((unsigned char *)self) + 0x138));
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043fdec to 0043fdef has its CatchHandler @ 00440078 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_DestroySSAE(pCVar4,*(StInfoSSAE **)(((unsigned char *)self) + 0x140));
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043fe1c to 0043fe1f has its CatchHandler @ 00440078 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_DestroySSAE(pCVar4,*(StInfoSSAE **)(((unsigned char *)self) + 0x148));
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043fe4c to 0043fe4f has its CatchHandler @ 00440078 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_DestroySSAE(pCVar4,*(StInfoSSAE **)(((unsigned char *)self) + 0x150));
    if (*(int *)(((unsigned char *)self) + 0x10c) == 1) {
      pSVar8 = (StSSAETbl *)&DAT_00b825c0;
    }
    else if (*(int *)(((unsigned char *)self) + 0x10c) == 2) {
      pSVar8 = (StSSAETbl *)&DAT_00b83028;
    }
    else {
      pSVar8 = (StSSAETbl *)&LIFT_DATA_AT(0xa81b58); /* NOTE: hand-fixed: undeclared UNK_ symbol */
    }
    pCVar7 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
    local_50 = (decltype(local_50))lift_load(&DAT_009e2ba8, 0, 8);
    if (pCVar7 == (CSSBPManager *)0x0) {
      pCVar7 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043febc to 0043febf has its CatchHandler @ 00440064 */
      CSSBPManager_CSSBPManager(pCVar7);
      *(CSSBPManager **)puVar2 = pCVar7;
    }
    pCVar4 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar7,1);
    CSprSSBP_AutoBindAnimationFromTbl(pCVar4,pSVar8,(StInfoSSAE **)(((unsigned char *)self) + 0x118),8,(StAutoBindOption *)&local_50,
               *(void **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x10));
    pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x118));
    if (pSVar9 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
      *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    }
    pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x120));
    if (pSVar9 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
      *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    }
    pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x128));
    if (pSVar9 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
      *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    }
    pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x130));
    if (pSVar9 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
      *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    }
    pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x138));
    if (pSVar9 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
      *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    }
    pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x140));
    if (pSVar9 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
      *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    }
    if (*(StInfoSSAE **)(((unsigned char *)self) + 0x148) != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),*(int *)(((unsigned char *)self) + 0x60));
    }
    pSVar9 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x150));
    if (pSVar9 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(pSVar9,*(int *)(((unsigned char *)self) + 0x60));
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(pSVar9,1,false);
      *(undefined2 *)(((unsigned char *)pSVar9) + 5) = 0x101;
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuTitle_reCheckMode(0x33fc40UL, (void *)static_cast<void (*)(CMenuTitle *)>(&CMenuTitle_reCheckMode));
