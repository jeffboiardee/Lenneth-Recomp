#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsChangeTargetButton @ 0x427cf4

/* CMenuManager_IsChangeTargetButton() */

undefined8 __thiscall CMenuManager_IsChangeTargetButton(CMenuManager *self)

{
  ulong uVar1;
  
  if ((*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0) ||
     (uVar1 = (decltype(uVar1))CMenuBattleMain_IsTargetChangeButtonPush(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10)),
     (uVar1 & 1) == 0)) {
    return 0;
  }
  return 1;
}


static lift_fn_register lift_reg_CMenuManager_IsChangeTargetButton(0x327cf4UL, (void *)static_cast<undefined8 (*)(CMenuManager *)>(&CMenuManager_IsChangeTargetButton));
