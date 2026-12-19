#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsTargetChangeButtonPush @ 0x451d88

/* CMenuBattleMain_IsTargetChangeButtonPush() */

bool __thiscall CMenuBattleMain_IsTargetChangeButtonPush(CMenuBattleMain *self)

{
  undefined *puVar1;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  if (((unsigned char *)self)[0x204] != (unsigned char)0x0) {
    if (((unsigned char *)self)[0x1c8] == (unsigned char)0x0) {
      return *(int *)(((unsigned char *)self) + 0x1d8) == 2;
    }
    if (*(int *)(((unsigned char *)self) + 0x1cc) == 0) {
      this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (this_00 == (CVPDataBase *)0x0) {
        this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00451de0 to 00451de3 has its CatchHandler @ 00451e00 */
        CVPDataBase_CVPDataBase(this_00);
        *(CVPDataBase **)puVar1 = this_00;
      }
      if (*(int *)(((unsigned char *)this_00) + 100) != 0) {
        return true;
      }
    }
  }
  return false;
}


static lift_fn_register lift_reg_CMenuBattleMain_IsTargetChangeButtonPush(0x351d88UL, (void *)static_cast<bool (*)(CMenuBattleMain *)>(&CMenuBattleMain_IsTargetChangeButtonPush));
