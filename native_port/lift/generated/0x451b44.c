#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsUseSkillCommand @ 0x451b44

/* CMenuBattleMain_IsUseSkillCommand(int) */

undefined8 __thiscall CMenuBattleMain_IsUseSkillCommand(CMenuBattleMain *self,int param_1)

{
  long *plVar1;
  undefined8 uVar2;
  
  if (((unsigned char *)self)[0x204] == (unsigned char)0x0) {
switchD_00451b6c_default:
    return 0;
  }
  switch(param_1) {
  case 0:
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x80));
    break;
  case 1:
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x88));
    break;
  case 2:
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x90));
    break;
  case 3:
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x98));
    break;
  default:
    goto switchD_00451b6c_default;
  }
                    /* WARNING: Could not recover jumptable at 0x00451b9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar2 = lift_icall((void *)(*plVar1 + 0x30), (void *)plVar1);
  return uVar2;
}


static lift_fn_register lift_reg_CMenuBattleMain_IsUseSkillCommand(0x351b44UL, (void *)static_cast<undefined8 (*)(CMenuBattleMain *, int)>(&CMenuBattleMain_IsUseSkillCommand));
