#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsCancelChanceTime @ 0x451e44

/* CMenuBattleMain_IsCancelChanceTime() */

undefined8 __thiscall CMenuBattleMain_IsCancelChanceTime(CMenuBattleMain *self)

{
  undefined *puVar1;
  undefined8 uVar2;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00451e74 to 00451e77 has its CatchHandler @ 00451ebc */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
  }
  if (((*(float *)(((unsigned char *)this_00) + 0x998) <= 0.0) && (((unsigned char *)self)[0x1c8] != (unsigned char)0x0)) ||
     ((*(long *)(((unsigned char *)self) + 0xc0) != 0 && (*(char *)(*(long *)(((unsigned char *)self) + 0xc0) + 0x94) != '\0')))) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


static lift_fn_register lift_reg_CMenuBattleMain_IsCancelChanceTime(0x351e44UL, (void *)static_cast<undefined8 (*)(CMenuBattleMain *)>(&CMenuBattleMain_IsCancelChanceTime));
