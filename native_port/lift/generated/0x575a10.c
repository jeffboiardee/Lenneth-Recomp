#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x575a10

/* Field_FldClearSave_initvars_init() */

extern "C" void Field_FldClearSave_initvars_init(void)

{
  DAT_00d49158 = 0;
  DAT_00d4915c = 0;
  DAT_00d49160 = 0;
  return;
}


static lift_fn_register lift_reg_Field_FldClearSave_initvars_init(0x475a10UL, (void *)static_cast<void (*)()>(&Field_FldClearSave_initvars_init));
