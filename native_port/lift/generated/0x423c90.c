#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetConfigEnvSeVal @ 0x423c90

/* CVPDataBase_GetConfigEnvSeVal() const */

undefined4 __thiscall CVPDataBase_GetConfigEnvSeVal(CVPDataBase *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 8);
}


static lift_fn_register lift_reg_CVPDataBase_GetConfigEnvSeVal(0x323c90UL, (void *)static_cast<undefined4 (*)(CVPDataBase *)>(&CVPDataBase_GetConfigEnvSeVal));
