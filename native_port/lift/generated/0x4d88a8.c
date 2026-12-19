#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pspSaveUpdate @ 0x4d88a8

undefined8 pspSaveUpdate(void)

{
  return 0;
}


static lift_fn_register lift_reg_pspSaveUpdate(0x3d88a8UL, (void *)static_cast<undefined8 (*)()>(&pspSaveUpdate));
