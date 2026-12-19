#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIsCampBattleVoiceUpdateFlag @ 0x4233ac

/* CVPDataBase_setIsCampBattleVoiceUpdateFlag(bool) */

void __thiscall CVPDataBase_setIsCampBattleVoiceUpdateFlag(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa42] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setIsCampBattleVoiceUpdateFlag(0x3233acUL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setIsCampBattleVoiceUpdateFlag));
