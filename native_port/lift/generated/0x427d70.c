#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsAttackCharge @ 0x427d70

/* CMenuManager_IsAttackCharge(int, int) */

bool __thiscall CMenuManager_IsAttackCharge(CMenuManager *self,int param_1,int param_2)

{
  ulong uVar1;
  
  if (((*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x74] != '\0') &&
     (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) != (CMenuBattleMain *)0x0)) {
    uVar1 = (decltype(uVar1))CMenuBattleMain_IsUseSkillCommand(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10),param_1);
    if ((uVar1 & 1) != 0) {
      return (bool)2;
    }
    uVar1 = (decltype(uVar1))CMenuBattleMain_IsAttackCommand(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10),param_1);
    if ((uVar1 & 1) != 0) {
      return true;
    }
  }
  return param_2 != 0;
}


static lift_fn_register lift_reg_CMenuManager_IsAttackCharge(0x327d70UL, (void *)static_cast<bool (*)(CMenuManager *, int, int)>(&CMenuManager_IsAttackCharge));
