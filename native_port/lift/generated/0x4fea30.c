#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitInstance @ 0x4fea30

/* CPSApp_InitInstance() */

extern "C" void CPSApp_InitInstance(void)

{
  return;
}


static lift_fn_register lift_reg_CPSApp_InitInstance(0x3fea30UL, (void *)static_cast<void (*)()>(&CPSApp_InitInstance));
