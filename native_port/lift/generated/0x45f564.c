#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isBackBattlePrac @ 0x45f564

/* CampDataBaseManager_isBackBattlePrac() */

byte CampDataBaseManager_isBackBattlePrac(void)

{
  undefined *puVar1;
  CVPDataBase *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  self = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (self == (CVPDataBase *)0x0) {
    self = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0045f58c to 0045f58f has its CatchHandler @ 0045f5a8 */
    CVPDataBase_CVPDataBase(self);
    *(CVPDataBase **)puVar1 = self;
  }
  return (byte)((unsigned char *)self)[0x48] >> 5 & 1;
}


static lift_fn_register lift_reg_CampDataBaseManager_isBackBattlePrac(0x35f564UL, (void *)static_cast<byte (*)()>(&CampDataBaseManager_isBackBattlePrac));
