#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGoTitleInCampFlag @ 0x423074

/* CVPDataBase_getGoTitleInCampFlag() const */

unsigned long __thiscall CVPDataBase_getGoTitleInCampFlag(CVPDataBase *self)

{
  return ((unsigned char *)self)[0xa3a];
}


static lift_fn_register lift_reg_CVPDataBase_getGoTitleInCampFlag(0x323074UL, (void *)static_cast<unsigned long (*)(CVPDataBase *)>(&CVPDataBase_getGoTitleInCampFlag));
