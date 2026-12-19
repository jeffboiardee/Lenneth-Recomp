#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCommonData @ 0x462068

/* CampDataBaseManager_getCommonData() */

undefined8 __thiscall CampDataBaseManager_getCommonData(CampDataBaseManager *self)

{
  undefined *puVar1;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00462090 to 00462093 has its CatchHandler @ 004620a8 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
  }
  return *(undefined8 *)(((unsigned char *)this_00) + 0x20);
}

static lift_fn_register lift_reg_CampDataBaseManager_getCommonData_362068(0x362068UL, (void *)static_cast<undefined8 (*)(CampDataBaseManager *)>(&CampDataBaseManager_getCommonData));
