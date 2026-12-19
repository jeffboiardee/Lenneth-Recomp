#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPartyMemberID @ 0x4620bc

/* CampDataBaseManager_getPartyMemberID(int) */

undefined1 __thiscall CampDataBaseManager_getPartyMemberID(CampDataBaseManager *self,int param_1)

{
  undefined *puVar1;
  undefined1 uVar2;
  long lVar3;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0046210c to 0046210f has its CatchHandler @ 0046214c */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
    lVar3 = *(long *)(((unsigned char *)this_00) + 0x28);
  }
  else {
    lVar3 = *(long *)(((unsigned char *)this_00) + 0x28);
  }
  if (lVar3 == 0) {
    uVar2 = 0;
  }
  else {
    if (param_1 == 1) {
      lVar3 = 2;
    }
    else if (param_1 == 2) {
      lVar3 = 1;
    }
    else {
      lVar3 = (long)param_1;
    }
    uVar2 = *(undefined1 *)(*(long *)(((unsigned char *)this_00) + 0x28) + lVar3 + 0x8a6);
  }
  return uVar2;
}


static lift_fn_register lift_reg_CampDataBaseManager_getPartyMemberID(0x3620bcUL, (void *)static_cast<undefined1 (*)(CampDataBaseManager *, int)>(&CampDataBaseManager_getPartyMemberID));
