#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getIsSkipCampBattleVoice @ 0x423538

/* CVPDataBase_getIsSkipCampBattleVoice() const */

unsigned long __thiscall CVPDataBase_getIsSkipCampBattleVoice(CVPDataBase *self)

{
  return ((unsigned char *)self)[0xa60];
}


static lift_fn_register lift_reg_CVPDataBase_getIsSkipCampBattleVoice(0x323538UL, (void *)static_cast<unsigned long (*)(CVPDataBase *)>(&CVPDataBase_getIsSkipCampBattleVoice));
