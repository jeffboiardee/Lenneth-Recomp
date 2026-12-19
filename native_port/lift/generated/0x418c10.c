#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// localExit @ 0x418c10

/* TitleScene_localExit() */

void __thiscall TitleScene_localExit(TitleScene *self)

{
  undefined *puVar1;
  undefined *puVar2;
  CVPDataBase *pCVar3;
  CMenuManager *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar3 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar3 == (CVPDataBase *)0x0) {
    pCVar3 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00418c40 to 00418c43 has its CatchHandler @ 00418ccc */
    CVPDataBase_CVPDataBase(pCVar3);
    *(CVPDataBase **)puVar1 = pCVar3;
  }
  CVPDataBase_setBackGroundColor(pCVar3,0,0,0);
  Title_CValkyrieTitleApp_exit(*(CValkyrieTitleApp **)(((unsigned char *)self) + 0x18));
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
  this_00 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
  if (this_00 == (CMenuManager *)0x0) {
    this_00 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 00418c80 to 00418c83 has its CatchHandler @ 00418cc8 */
    CMenuManager_CMenuManager(this_00);
    *(CMenuManager **)puVar2 = this_00;
  }
  CMenuManager_ExitTitle(this_00);
  pCVar3 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
  if (pCVar3 == (CVPDataBase *)0x0) {
    pCVar3 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00418ca4 to 00418ca7 has its CatchHandler @ 00418cc4 */
    CVPDataBase_CVPDataBase(pCVar3);
    *(CVPDataBase **)puVar1 = pCVar3;
  }
  CVPDataBase_setIsEndTitleEndFlag(pCVar3,false);
  return;
}


static lift_fn_register lift_reg_TitleScene_localExit(0x318c10UL, (void *)static_cast<void (*)(TitleScene *)>(&TitleScene_localExit));
