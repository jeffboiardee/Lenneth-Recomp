#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6ea26c

/* Title_TitLogo_initvars_init() */

extern "C" void Title_TitLogo_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_Title_TitLogo_initvars_init(0x5ea26cUL, (void *)static_cast<void (*)()>(&Title_TitLogo_initvars_init));
