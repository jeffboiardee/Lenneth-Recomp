#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// titleInit @ 0x6ebabc

/* Title_CValkyrieTitleApp_titleInit() */

void __thiscall Title_CValkyrieTitleApp_titleInit(CValkyrieTitleApp *self)

{
  undefined *puVar1;
  ulong uVar2;
  int iVar3;
  CVPDataBase *pCVar4;
  CMenuManager *pCVar5;
  
  Title_TitleInit((Title *)self);  // NOTE: hand-fixed: the callee is Title::TitleInit() (0x5ebbfc), mis-namespaced by Ghidra
  setType((CAMPCOMMANDDATA *)lift_load(&PTR_CommandData_00bc4b68, 0, 8));
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar4 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar4 == (CVPDataBase *)0x0) {
    pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 006ebaf8 to 006ebafb has its CatchHandler @ 006ebbe4 */
    CVPDataBase_CVPDataBase(pCVar4);
    *(CVPDataBase **)puVar1 = pCVar4;
  }
  uVar2 = (decltype(uVar2))CVPDataBase_IsSaveDataExist(pCVar4);
  if ((uVar2 & 1) == 0) {
    iVar3 = 0;
  }
  else {
    pCVar4 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
    if (pCVar4 == (CVPDataBase *)0x0) {
      pCVar4 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 006ebb20 to 006ebb23 has its CatchHandler @ 006ebbd4 */
      CVPDataBase_CVPDataBase(pCVar4);
      *(CVPDataBase **)puVar1 = pCVar4;
    }
    uVar2 = (decltype(uVar2))CVPDataBase_IsCeraficGateEnable(pCVar4);
    iVar3 = 1;
    if ((uVar2 & 1) != 0) {
      iVar3 = 2;
    }
  }
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
  pCVar5 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
  if (pCVar5 == (CMenuManager *)0x0) {
    pCVar5 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ebb60 to 006ebb63 has its CatchHandler @ 006ebbd8 */
    CMenuManager_CMenuManager(pCVar5);
    *(CMenuManager **)puVar1 = pCVar5;
  }
  CMenuManager_OpenTitle(pCVar5,iVar3);
  if (*(char *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x5c6) != '\t') {
    return;
  }
  pCVar5 = (CMenuManager *)(*(CMenuManager **)puVar1);
  if (pCVar5 == (CMenuManager *)0x0) {
    pCVar5 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006ebba0 to 006ebba3 has its CatchHandler @ 006ebbd0 */
    CMenuManager_CMenuManager(pCVar5);
    *(CMenuManager **)puVar1 = pCVar5;
  }
  CMenuManager_SetTitleMovieMode(pCVar5,true);
  return;
}


static lift_fn_register lift_reg_Title_CValkyrieTitleApp_titleInit(0x5ebabcUL, (void *)static_cast<void (*)(CValkyrieTitleApp *)>(&Title_CValkyrieTitleApp_titleInit));
