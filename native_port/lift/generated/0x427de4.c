#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsBattleConfigButton @ 0x427de4

/* CMenuManager_IsBattleConfigButton(int) */

bool __thiscall CMenuManager_IsBattleConfigButton(CMenuManager *self,int param_1)

{
  ulong uVar1;
  
  if (((unsigned char *)self)[0x34] == (unsigned char)0x0) {
    return param_1 != 0;
  }
  if ((*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0) ||
     (uVar1 = (decltype(uVar1))CMenuBattleMain_IsBattleMenuCommand(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10)),
     (uVar1 & 1) == 0)) {
    return false;
  }
  return true;
}


static lift_fn_register lift_reg_CMenuManager_IsBattleConfigButton(0x327de4UL, (void *)static_cast<bool (*)(CMenuManager *, int)>(&CMenuManager_IsBattleConfigButton));
