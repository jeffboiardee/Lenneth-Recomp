#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setOpeningMovieFlag @ 0x423090

/* CVPDataBase_setOpeningMovieFlag(bool) */

void __thiscall CVPDataBase_setOpeningMovieFlag(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa3c] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setOpeningMovieFlag(0x323090UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setOpeningMovieFlag));
