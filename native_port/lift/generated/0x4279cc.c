#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsTitleMenu @ 0x4279cc

/* CMenuManager_IsTitleMenu() */

bool __thiscall CMenuManager_IsTitleMenu(CMenuManager *self)

{
  return *(long *)self != 0;
}


static lift_fn_register lift_reg_CMenuManager_IsTitleMenu(0x3279ccUL, (void *)static_cast<bool (*)(CMenuManager *)>(&CMenuManager_IsTitleMenu));
