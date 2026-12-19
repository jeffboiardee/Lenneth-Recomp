#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMatPower @ 0x462638

/* CampDataBaseManager_getMatPower() */

undefined4 __thiscall CampDataBaseManager_getMatPower(CampDataBaseManager *self)

{
  undefined *puVar1;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00462660 to 00462663 has its CatchHandler @ 0046267c */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
  }
  return *(undefined4 *)(*(long *)(((unsigned char *)this_00) + 0x28) + 8);
}

static lift_fn_register lift_reg_CampDataBaseManager_getMatPower_362638(0x362638UL, (void *)static_cast<undefined4 (*)(CampDataBaseManager *)>(&CampDataBaseManager_getMatPower));
