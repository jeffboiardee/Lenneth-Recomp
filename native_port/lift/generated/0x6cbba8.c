#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6cbba8

/* ika_initvars_init() */

extern "C" void ika_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53620 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53628 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_ika_initvars_init(0x5cbba8UL, (void *)static_cast<void (*)()>(&ika_initvars_init));
