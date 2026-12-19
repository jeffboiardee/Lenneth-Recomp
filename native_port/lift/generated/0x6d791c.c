#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6d791c

/* nec_sent_initvars_init() */

extern "C" void nec_sent_initvars_init(void)

{
  DAT_00d53798 = 0;
  DAT_00d537a0 = 0;
  return;
}


static lift_fn_register lift_reg_nec_sent_initvars_init(0x5d791cUL, (void *)static_cast<void (*)()>(&nec_sent_initvars_init));
