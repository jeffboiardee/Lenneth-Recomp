#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// xpInitSPAD @ 0x4efa34

extern "C" void xpInitSPAD(undefined8 param_1)
{
  *(uint64_t *)&DAT_00c26120 = (uint64_t)(param_1);
  return;
}


static lift_fn_register lift_reg_xpInitSPAD(0x3efa34UL, (void *)static_cast<void (*)(undefined8)>(&xpInitSPAD));
