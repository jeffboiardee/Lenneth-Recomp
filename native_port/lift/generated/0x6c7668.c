#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6c7668

/* Gmist_initvars_init() */

extern "C" void Gmist_initvars_init(void)

{
  *(uint32_t *)&DAT_00d535b8 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Gmist_initvars_init(0x5c7668UL, (void *)static_cast<void (*)()>(&Gmist_initvars_init));
