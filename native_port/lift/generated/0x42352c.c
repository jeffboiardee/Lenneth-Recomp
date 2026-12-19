#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIsSkipCampBattleVoice @ 0x42352c

/* CVPDataBase_setIsSkipCampBattleVoice(bool) */

void __thiscall CVPDataBase_setIsSkipCampBattleVoice(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa60] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setIsSkipCampBattleVoice(0x32352cUL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setIsSkipCampBattleVoice));
