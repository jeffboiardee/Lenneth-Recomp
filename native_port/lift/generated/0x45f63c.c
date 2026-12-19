#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isEnterGodMode @ 0x45f63c

/* CampDataBaseManager_isEnterGodMode() */

bool CampDataBaseManager_isEnterGodMode(void)

{
  alignas(8) unsigned char CVar1[0xa68];
  undefined *puVar2;
  bool bVar3;
  CVPDataBase *self;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  self = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (self == (CVPDataBase *)0x0) {
    self = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0045f680 to 0045f683 has its CatchHandler @ 0045f6a0 */
    CVPDataBase_CVPDataBase(self);
    *(CVPDataBase **)puVar2 = self;
    lift_store(&CVar1, (uint64_t)(((unsigned char *)self)[0x49]));
  }
  else {
    lift_store(&CVar1, (uint64_t)(((unsigned char *)self)[0x49]));
  }
  if (((byte)lift_load(&CVar1, 0, 1) >> 1 & 1) == 0) {
    bVar3 = *(short *)(*(long *)(((unsigned char *)self) + 0x20) + 0xc) == 0x800;
  }
  else {
    bVar3 = false;
  }
  return bVar3;
}


static lift_fn_register lift_reg_CampDataBaseManager_isEnterGodMode(0x35f63cUL, (void *)static_cast<bool (*)()>(&CampDataBaseManager_isEnterGodMode));
