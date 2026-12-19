#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isEnterRestMode @ 0x45f6b4

/* CampDataBaseManager_isEnterRestMode() */

bool CampDataBaseManager_isEnterRestMode(void)

{
  undefined *puVar1;
  CVPDataBase *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  self = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (self == (CVPDataBase *)0x0) {
    self = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0045f6dc to 0045f6df has its CatchHandler @ 0045f700 */
    CVPDataBase_CVPDataBase(self);
    *(CVPDataBase **)puVar1 = self;
  }
  return *(short *)(*(long *)(((unsigned char *)self) + 0x20) + 0xc) == 0x800;
}


static lift_fn_register lift_reg_CampDataBaseManager_isEnterRestMode(0x35f6b4UL, (void *)static_cast<bool (*)()>(&CampDataBaseManager_isEnterRestMode));
