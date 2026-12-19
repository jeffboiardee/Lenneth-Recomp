#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroy @ 0x4110a0

/* ss_SsPartState_destroy() */

void ss_SsPartState_destroy(void)

{
  return;
}


static lift_fn_register lift_reg_ss_SsPartState_destroy(0x3110a0UL, (void *)static_cast<void (*)()>(&ss_SsPartState_destroy));
