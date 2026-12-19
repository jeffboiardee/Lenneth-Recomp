#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x566950

/* Field_FldSound_initvars_init() */

extern "C" void Field_FldSound_initvars_init(void)

{
  *(undefined8 *)lift_load(&PTR_LoopSETable_00bc51b0, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_Field_FldSound_initvars_init(0x466950UL, (void *)static_cast<void (*)()>(&Field_FldSound_initvars_init));
