#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// logoInit @ 0x6eb97c

/* Title_CValkyrieTitleApp_logoInit() */

undefined8 Title_CValkyrieTitleApp_logoInit(void)

{
  unsigned char CVar1;
  undefined *puVar2;
  undefined8 uVar3;
  CMenuManager *self;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
  self = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
  if (self == (CMenuManager *)0x0) {
    self = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 006eb9cc to 006eb9cf has its CatchHandler @ 006eba10 */
    CMenuManager_CMenuManager(self);
    *(CMenuManager **)puVar2 = self;
    CVar1 = ((unsigned char *)self)[0x34];
  }
  else {
    CVar1 = ((unsigned char *)self)[0x34];
  }
  if (CVar1 == (unsigned char)0x0) {
    uVar3 = (decltype(uVar3))Title_LogoMainInit();
    return uVar3;
  }
  if (*(char *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x5c6) == '\t') {
    uVar3 = 0;
  }
  else {
    if (((unsigned char *)self)[0x35] == (unsigned char)0x0) {
      CMenuManager_OpenLogo(self);
    }
    else {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x35) = 0x0;
    }
    uVar3 = 1;
  }
  return uVar3;
}


static lift_fn_register lift_reg_Title_CValkyrieTitleApp_logoInit(0x5eb97cUL, (void *)static_cast<undefined8 (*)()>(&Title_CValkyrieTitleApp_logoInit));
