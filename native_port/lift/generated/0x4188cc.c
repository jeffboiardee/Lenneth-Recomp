#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x4188cc

/* TitleScene_init() */

void __thiscall TitleScene_init(TitleScene *self)

{
  undefined *puVar1;
  byte bVar2;
  CVPDataBase *this_00;
  
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x18), *(long **)(((unsigned char *)self) + 0x18));
  Title_CValkyrieTitleApp_newInit();
  bVar2 = Title_CValkyrieTitleApp_logoInit();
  ((unsigned char *)self)[0x24] = (unsigned char)(bVar2 & 1);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00418924 to 00418927 has its CatchHandler @ 0041894c */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
  }
  CVPDataBase_setGoTitleInCampFlag(this_00,false);
  *(undefined4 *)(((unsigned char *)self) + 0x20) = 0;
  return;
}


static lift_fn_register lift_reg_TitleScene_init(0x3188ccUL, (void *)static_cast<void (*)(TitleScene *)>(&TitleScene_init));
