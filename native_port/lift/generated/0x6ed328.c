#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6ed328

/* Title_TitNew_initvars_init() */

extern "C" void Title_TitNew_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_Title_TitNew_initvars_init(0x5ed328UL, (void *)static_cast<void (*)()>(&Title_TitNew_initvars_init));
