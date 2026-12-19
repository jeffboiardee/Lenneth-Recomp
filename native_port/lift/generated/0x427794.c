#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// debugCommand @ 0x427794

/* CMenuManager_debugCommand() */

extern "C" void CMenuManager_debugCommand(void)

{
  return;
}


static lift_fn_register lift_reg_CMenuManager_debugCommand(0x327794UL, (void *)static_cast<void (*)()>(&CMenuManager_debugCommand));
