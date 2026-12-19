#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x64c8cc

/* cave_initvars_init() */

extern "C" void cave_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_cave_initvars_init(0x54c8ccUL, (void *)static_cast<void (*)()>(&cave_initvars_init));
