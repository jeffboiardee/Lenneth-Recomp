#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetTitleScreen @ 0x42305c

/* CVPDataBase_SetTitleScreen(bool) */

void __thiscall CVPDataBase_SetTitleScreen(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa39] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_SetTitleScreen(0x32305cUL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_SetTitleScreen));
