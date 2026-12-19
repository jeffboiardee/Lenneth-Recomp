#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x66ca54

/* jail_initvars_init() */

extern "C" void jail_initvars_init(void)

{
  *(uint32_t *)&DAT_00d52ae8 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52aec = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_jail_initvars_init(0x56ca54UL, (void *)static_cast<void (*)()>(&jail_initvars_init));
