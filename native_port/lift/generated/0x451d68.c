#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsBattleMenuCommand @ 0x451d68

/* CMenuBattleMain_IsBattleMenuCommand() */

bool __thiscall CMenuBattleMain_IsBattleMenuCommand(CMenuBattleMain *self)

{
  if (((unsigned char *)self)[0x204] == (unsigned char)0x0) {
    return false;
  }
  return *(int *)(((unsigned char *)self) + 0x1d8) == 4;
}


static lift_fn_register lift_reg_CMenuBattleMain_IsBattleMenuCommand(0x351d68UL, (void *)static_cast<bool (*)(CMenuBattleMain *)>(&CMenuBattleMain_IsBattleMenuCommand));
