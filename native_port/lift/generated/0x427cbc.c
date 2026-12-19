#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsSpecialAttackCommand @ 0x427cbc

/* CMenuManager_IsSpecialAttackCommand(int) */

undefined8 __thiscall CMenuManager_IsSpecialAttackCommand(CMenuManager *self,int param_1)

{
  ulong uVar1;
  
  if (((((unsigned char *)self)[0x34] == (unsigned char)0x0) ||
      (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0)) ||
     (uVar1 = (decltype(uVar1))CMenuBattleMain_IsAttackCommand(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10),param_1),
     (uVar1 & 1) == 0)) {
    return 0;
  }
  return 1;
}


static lift_fn_register lift_reg_CMenuManager_IsSpecialAttackCommand(0x327cbcUL, (void *)static_cast<undefined8 (*)(CMenuManager *, int)>(&CMenuManager_IsSpecialAttackCommand));
