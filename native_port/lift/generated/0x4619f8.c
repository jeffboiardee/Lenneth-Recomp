#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNowPriod @ 0x4619f8

/* CampDataBaseManager_getNowPriod() */

undefined1 __thiscall CampDataBaseManager_getNowPriod(CampDataBaseManager *self)

{
  undefined *puVar1;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00461a20 to 00461a23 has its CatchHandler @ 00461a3c */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
  }
  return *(undefined1 *)(*(long *)(((unsigned char *)this_00) + 0x20) + 0x10);
}

static lift_fn_register lift_reg_CampDataBaseManager_getNowPriod_3619f8(0x3619f8UL, (void *)static_cast<undefined1 (*)(CampDataBaseManager *)>(&CampDataBaseManager_getNowPriod));
