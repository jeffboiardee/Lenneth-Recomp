#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_SCRISoundManager_changeSEGamePan @ 0x3f7a34

void Lib_SCRISoundManager_changeSEGamePan__0x3f7a34(int param_1,int param_2)

{
  Lib_CRISoundManager *self;
  
  self = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
  fine_lib_Lib_CRISoundManager_changeSEGamePan(self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_Lib_SCRISoundManager_changeSEGamePan(0x2f7a34UL, (void *)static_cast<void (*)(int, int)>(&Lib_SCRISoundManager_changeSEGamePan__0x3f7a34));
