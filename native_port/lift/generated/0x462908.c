#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getValkyrieValuePoint @ 0x462908

/* CampDataBaseManager_getValkyrieValuePoint() */

long CampDataBaseManager_getValkyrieValuePoint(void)

{
  undefined *puVar1;
  CVPDataBase *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  self = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (self == (CVPDataBase *)0x0) {
    self = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00462930 to 00462933 has its CatchHandler @ 0046294c */
    CVPDataBase_CVPDataBase(self);
    *(CVPDataBase **)puVar1 = self;
  }
  return (long)*(short *)(*(long *)(((unsigned char *)self) + 0x28) + 0x178);
}


static lift_fn_register lift_reg_CampDataBaseManager_getValkyrieValuePoint(0x362908UL, (void *)static_cast<long (*)()>(&CampDataBaseManager_getValkyrieValuePoint));
