#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPrologFlag @ 0x4230d8

/* CVPDataBase_getPrologFlag() const */

unsigned long __thiscall CVPDataBase_getPrologFlag(CVPDataBase *self)

{
  return ((unsigned char *)self)[0xa3f];
}


static lift_fn_register lift_reg_CVPDataBase_getPrologFlag(0x3230d8UL, (void *)static_cast<unsigned long (*)(CVPDataBase *)>(&CVPDataBase_getPrologFlag));
