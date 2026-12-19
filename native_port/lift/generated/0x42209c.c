#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getIsGoSeraficFlag @ 0x42209c

/* CVPDataBase_getIsGoSeraficFlag() const */

unsigned long __thiscall CVPDataBase_getIsGoSeraficFlag(CVPDataBase *self)

{
  return ((unsigned char *)self)[0x9da];
}


static lift_fn_register lift_reg_CVPDataBase_getIsGoSeraficFlag(0x32209cUL, (void *)static_cast<unsigned long (*)(CVPDataBase *)>(&CVPDataBase_getIsGoSeraficFlag));
