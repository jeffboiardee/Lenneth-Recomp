#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Init @ 0x426e78

/* CMenuBase_Init() */

extern "C" void CMenuBase_Init(void)

{
  return;
}


static lift_fn_register lift_reg_CMenuBase_Init(0x326e78UL, (void *)static_cast<void (*)()>(&CMenuBase_Init));
