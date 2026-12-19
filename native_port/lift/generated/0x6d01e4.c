#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6d01e4

/* lich_initvars_init() */

extern "C" void lich_initvars_init(void)

{
  *(uint32_t *)&DAT_00d536c0 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d536c4 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_lich_initvars_init(0x5d01e4UL, (void *)static_cast<void (*)()>(&lich_initvars_init));
