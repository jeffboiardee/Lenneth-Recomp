#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isWorldMap @ 0x464328

/* CampDataBaseManager_isWorldMap() */

bool CampDataBaseManager_isWorldMap(void)

{
  undefined *puVar1;
  CVPDataBase *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  self = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (self == (CVPDataBase *)0x0) {
    self = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00464350 to 00464353 has its CatchHandler @ 00464374 */
    CVPDataBase_CVPDataBase(self);
    *(CVPDataBase **)puVar1 = self;
  }
  return *(short *)(*(long *)(((unsigned char *)self) + 0x20) + 0xc) == 0x800;
}


static lift_fn_register lift_reg_CampDataBaseManager_isWorldMap(0x364328UL, (void *)static_cast<bool (*)()>(&CampDataBaseManager_isWorldMap));
