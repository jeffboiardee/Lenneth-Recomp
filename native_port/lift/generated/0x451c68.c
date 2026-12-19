#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getAutoBattleLogic @ 0x451c68

/* CMenuBattleMain_getAutoBattleLogic(int) */

undefined8 __thiscall CMenuBattleMain_getAutoBattleLogic(CMenuBattleMain *self,int param_1)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  CMenuManager *this_00;
  CVPDataBase *this_01;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
  if ((*(int *)(((unsigned char *)self) + 0x1cc) < 1) && (((unsigned char *)self)[0x204] != (unsigned char)0x0)) {
    this_00 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
    if (this_00 == (CMenuManager *)0x0) {
      this_00 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 00451cc0 to 00451cc3 has its CatchHandler @ 00451d54 */
      CMenuManager_CMenuManager(this_00);
      *(CMenuManager **)puVar2 = this_00;
    }
    puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
    iVar1 = *(int *)(((unsigned char *)this_00) + 0x24);
    this_01 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (this_01 == (CVPDataBase *)0x0) {
      this_01 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00451ce8 to 00451ceb has its CatchHandler @ 00451d48 */
      CVPDataBase_CVPDataBase(this_01);
      *(CVPDataBase **)puVar2 = this_01;
    }
    if (((0.0 < *(float *)(((unsigned char *)this_01) + 0x998)) && (iVar1 % 0x20 == param_1 * 3)) &&
       (uVar3 = (decltype(uVar3))Random(), uVar3 % 100 < 0x46)) {
      return 1;
    }
  }
  return 0;
}


static lift_fn_register lift_reg_CMenuBattleMain_getAutoBattleLogic(0x351c68UL, (void *)static_cast<undefined8 (*)(CMenuBattleMain *, int)>(&CMenuBattleMain_getAutoBattleLogic));
