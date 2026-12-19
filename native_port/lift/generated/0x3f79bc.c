#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_SCRISoundManager_stopSEGame @ 0x3f79bc

void Lib_SCRISoundManager_stopSEGame__0x3f79bc(int param_1)

{
  Lib_CRISoundManager *self;
  
  self = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
  fine_lib_Lib_CRISoundManager_stopSEGame(self,param_1);
  return;
}


static lift_fn_register lift_reg_Lib_SCRISoundManager_stopSEGame(0x2f79bcUL, (void *)static_cast<void (*)(int)>(&Lib_SCRISoundManager_stopSEGame__0x3f79bc));
