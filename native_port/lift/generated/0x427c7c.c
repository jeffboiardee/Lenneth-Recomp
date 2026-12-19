#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsReAttackCommand @ 0x427c7c

/* CMenuManager_IsReAttackCommand(int) */

undefined8 __thiscall CMenuManager_IsReAttackCommand(CMenuManager *self,int param_1)

{
  ulong uVar1;
  
  if (((((uint)param_1 < 4) && (((unsigned char *)self)[0x34] != (unsigned char)0x0)) &&
      (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) != (CMenuBattleMain *)0x0)) &&
     (uVar1 = (decltype(uVar1))CMenuBattleMain_IsAttackCommand(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10),param_1),
     (uVar1 & 1) != 0)) {
    return 1;
  }
  return 0;
}


static lift_fn_register lift_reg_CMenuManager_IsReAttackCommand(0x327c7cUL, (void *)static_cast<undefined8 (*)(CMenuManager *, int)>(&CMenuManager_IsReAttackCommand));
