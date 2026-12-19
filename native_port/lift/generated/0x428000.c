#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CloseCampMenu @ 0x428000

/* CMenuManager_CloseCampMenu() */

void __thiscall CMenuManager_CloseCampMenu(CMenuManager *self)

{
  if (*(CMenuCampMain **)(((unsigned char *)self) + 0x18) == (CMenuCampMain *)0x0) {
    return;
  }
  CMenuCampMain_closeFunc(*(CMenuCampMain **)(((unsigned char *)self) + 0x18));
  return;
}


static lift_fn_register lift_reg_CMenuManager_CloseCampMenu(0x328000UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_CloseCampMenu));
