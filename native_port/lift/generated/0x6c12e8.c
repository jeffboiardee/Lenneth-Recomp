#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6c12e8

/* g_demon_initvars_init() */

extern "C" void g_demon_initvars_init(void)

{
  *(uint64_t *)&DAT_00d534d8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d534e0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d534e8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d534f0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d534f8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53500 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53508 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53510 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53518 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53520 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53528 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53530 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53538 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53540 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53548 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53550 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_g_demon_initvars_init(0x5c12e8UL, (void *)static_cast<void (*)()>(&g_demon_initvars_init));
