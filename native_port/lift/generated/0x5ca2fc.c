#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pspSasSetPitch @ 0x5ca2fc

void pspSasSetPitch(void)

{
  return;
}


static lift_fn_register lift_reg_pspSasSetPitch(0x4ca2fcUL, (void *)static_cast<void (*)()>(&pspSasSetPitch));
