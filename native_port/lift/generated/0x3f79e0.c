#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_SCRISoundManager_changeSEGameVolume @ 0x3f79e0

void Lib_SCRISoundManager_changeSEGameVolume(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = fine_lib_Lib_CRISoundManager_getInstance();
  fine_lib_Lib_CRISoundManager_changeSEGameVolume(iVar1,param_1,param_2,param_3,param_4);
  return;
}


static lift_fn_register lift_reg_Lib_SCRISoundManager_changeSEGameVolume(0x2f79e0UL, (void *)static_cast<void (*)(int, int, int, int)>(&Lib_SCRISoundManager_changeSEGameVolume));
