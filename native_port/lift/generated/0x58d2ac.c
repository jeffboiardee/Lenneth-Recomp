#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x58d2ac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Field_FldMap_initvars_init() */

extern "C" void Field_FldMap_initvars_init(void)

{
  *(uint32_t *)&DAT_00d4a5e8 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d4a5ec = (uint32_t)(0);
  *(uint32_t *)&DAT_00d4a5f0 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d4a5f4 = (uint32_t)(0);
  *(uint64_t *)&DAT_00d4a5f8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d4a600 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d4a608 = (uint64_t)(0);
  *(uint64_t *)&_DAT_00d4a610 = (uint64_t)(0);
  *(uint64_t *)&_DAT_00d4a618 = (uint64_t)(0);
  DAT_00d4a628 = 0;
  *(uint32_t *)&DAT_00d4a62c = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Field_FldMap_initvars_init(0x48d2acUL, (void *)static_cast<void (*)()>(&Field_FldMap_initvars_init));
