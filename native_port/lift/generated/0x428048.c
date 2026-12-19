#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsCampMode @ 0x428048

/* CMenuManager_IsCampMode() */

bool __thiscall CMenuManager_IsCampMode(CMenuManager *self)

{
  return *(long *)(((unsigned char *)self) + 0x18) != 0;
}


static lift_fn_register lift_reg_CMenuManager_IsCampMode(0x328048UL, (void *)static_cast<bool (*)(CMenuManager *)>(&CMenuManager_IsCampMode));
