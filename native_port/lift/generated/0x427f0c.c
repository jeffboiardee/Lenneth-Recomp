#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetSEClickOnOff @ 0x427f0c

/* CMenuManager_SetSEClickOnOff(bool) */

void __thiscall CMenuManager_SetSEClickOnOff(CMenuManager *self,bool param_1)

{
  if (*(long *)(((unsigned char *)self) + 0x10) != 0) {
    *(bool *)(*(long *)(((unsigned char *)self) + 0x10) + 0x209) = param_1;
  }
  return;
}


static lift_fn_register lift_reg_CMenuManager_SetSEClickOnOff(0x327f0cUL, (void *)static_cast<void (*)(CMenuManager *, bool)>(&CMenuManager_SetSEClickOnOff));
