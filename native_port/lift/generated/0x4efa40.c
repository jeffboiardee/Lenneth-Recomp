#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// xpGetSPADAddress @ 0x4efa40

undefined8 xpGetSPADAddress(void)

{
  return (*(int64_t *)&DAT_00c26120);
}


static lift_fn_register lift_reg_xpGetSPADAddress(0x3efa40UL, (void *)static_cast<undefined8 (*)()>(&xpGetSPADAddress));
