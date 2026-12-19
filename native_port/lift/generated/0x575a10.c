#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x575a10

/* Field_FldClearSave_initvars_init() */

extern "C" void Field_FldClearSave_initvars_init(void)

{
  *(uint32_t *)&DAT_00d49158 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d4915c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d49160 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Field_FldClearSave_initvars_init(0x475a10UL, (void *)static_cast<void (*)()>(&Field_FldClearSave_initvars_init));
