#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getIsMuteSe @ 0x423ca4

/* CVPDataBase_getIsMuteSe() const */

unsigned long __thiscall CVPDataBase_getIsMuteSe(CVPDataBase *self)

{
  return ((unsigned char *)self)[0xa49];
}


static lift_fn_register lift_reg_CVPDataBase_getIsMuteSe(0x323ca4UL, (void *)static_cast<unsigned long (*)(CVPDataBase *)>(&CVPDataBase_getIsMuteSe));
