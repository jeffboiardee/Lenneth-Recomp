#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsCheatEnable @ 0x421e84

/* CVPDataBase_IsCheatEnable(enCheatFlag) */

bool __thiscall CVPDataBase_IsCheatEnable(undefined8 param_1,uint param_2)

{
  undefined *puVar1;
  StSaveData *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
  self = (StSaveData *)(*(StSaveData **)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8));
  if (self == (StSaveData *)0x0) {
    self = (StSaveData *)(lift_new(0x594));
    CVPSystemData_StSaveData_StSaveData(self);
    *(StSaveData **)puVar1 = self;
  }
  return (*(uint *)(((unsigned char *)self) + 0x20) & param_2) != 0;
}


static lift_fn_register lift_reg_CVPDataBase_IsCheatEnable(0x321e84UL, (void *)static_cast<bool (*)(undefined8, uint)>(&CVPDataBase_IsCheatEnable));
