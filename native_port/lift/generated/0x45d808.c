#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCharaName @ 0x45d808

/* CampDataBaseManager_getCharaName(int) */

void __thiscall CampDataBaseManager_getCharaName(CampDataBaseManager *self,int param_1)

{
  undefined *puVar1;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0045d838 to 0045d83b has its CatchHandler @ 0045d858 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
  }
  CVPDataBase_GetCharacterName(this_00,param_1);
  return;
}


static lift_fn_register lift_reg_CampDataBaseManager_getCharaName(0x35d808UL, (void *)static_cast<void (*)(CampDataBaseManager *, int)>(&CampDataBaseManager_getCharaName));
