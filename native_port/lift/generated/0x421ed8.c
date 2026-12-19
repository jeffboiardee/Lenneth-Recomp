#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetCheatEnable @ 0x421ed8

/* CVPDataBase_SetCheatEnable(enCheatFlag, bool) */

void __thiscall CVPDataBase_SetCheatEnable(undefined8 param_1,uint param_2,uint param_3)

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
  if ((param_3 & 1) == 0) {
    param_2 = *(uint *)(((unsigned char *)self) + 0x20) & (param_2 ^ 0xffffffff);
  }
  else {
    param_2 = *(uint *)(((unsigned char *)self) + 0x20) | param_2;
  }
  *(uint *)(((unsigned char *)self) + 0x20) = param_2;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_SetCheatEnable(0x321ed8UL, (void *)static_cast<void (*)(undefined8, uint, uint)>(&CVPDataBase_SetCheatEnable));
