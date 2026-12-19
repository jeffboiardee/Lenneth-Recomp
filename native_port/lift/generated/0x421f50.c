#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// LaunchBook @ 0x421f50

/* CVPDataBase_LaunchBook() */

extern "C" void CVPDataBase_LaunchBook(void)

{
  return;
}


static lift_fn_register lift_reg_CVPDataBase_LaunchBook(0x321f50UL, (void *)static_cast<void (*)()>(&CVPDataBase_LaunchBook));
