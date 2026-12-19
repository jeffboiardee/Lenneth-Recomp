#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGameModeForOpening @ 0x422058

/* CVPDataBase_setGameModeForOpening(int) */

void __thiscall CVPDataBase_setGameModeForOpening(CVPDataBase *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x9d4) = param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setGameModeForOpening(0x322058UL, (void *)static_cast<void (*)(CVPDataBase *, int)>(&CVPDataBase_setGameModeForOpening));
