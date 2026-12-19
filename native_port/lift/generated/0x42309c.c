#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getOpeningMovieFlag @ 0x42309c

/* CVPDataBase_getOpeningMovieFlag() const */

unsigned long __thiscall CVPDataBase_getOpeningMovieFlag(CVPDataBase *self)

{
  return ((unsigned char *)self)[0xa3c];
}


static lift_fn_register lift_reg_CVPDataBase_getOpeningMovieFlag(0x32309cUL, (void *)static_cast<unsigned long (*)(CVPDataBase *)>(&CVPDataBase_getOpeningMovieFlag));
