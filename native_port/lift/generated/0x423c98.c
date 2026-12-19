#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIsMuteSe @ 0x423c98

/* CVPDataBase_setIsMuteSe(bool) */

void __thiscall CVPDataBase_setIsMuteSe(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa49] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setIsMuteSe(0x323c98UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setIsMuteSe));
