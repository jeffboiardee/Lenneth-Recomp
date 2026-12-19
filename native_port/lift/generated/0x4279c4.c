#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ExitTitle @ 0x4279c4

/* CMenuManager_ExitTitle() */

void __thiscall CMenuManager_ExitTitle(CMenuManager *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x34) = 0x0;
  return;
}


static lift_fn_register lift_reg_CMenuManager_ExitTitle(0x3279c4UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_ExitTitle));
