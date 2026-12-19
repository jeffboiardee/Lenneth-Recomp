#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPriodMax @ 0x4619a0

/* CampDataBaseManager_getPriodMax() */

undefined1 __thiscall CampDataBaseManager_getPriodMax(CampDataBaseManager *self)

{
  undefined *puVar1;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004619c8 to 004619cb has its CatchHandler @ 004619e4 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
  }
  return *(undefined1 *)(*(long *)(((unsigned char *)this_00) + 0x20) + 0x11);
}

static lift_fn_register lift_reg_CampDataBaseManager_getPriodMax_3619a0(0x3619a0UL, (void *)static_cast<undefined1 (*)(CampDataBaseManager *)>(&CampDataBaseManager_getPriodMax));
