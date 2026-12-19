#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CampDataBaseManager @ 0x45d544

/* CampDataBaseManager_CampDataBaseManager() */

void __thiscall CampDataBaseManager_CampDataBaseManager(CampDataBaseManager *self)

{
  return;
}


static lift_fn_register lift_reg_CampDataBaseManager_CampDataBaseManager(0x35d544UL, (void *)static_cast<void (*)(CampDataBaseManager *)>(&CampDataBaseManager_CampDataBaseManager));
