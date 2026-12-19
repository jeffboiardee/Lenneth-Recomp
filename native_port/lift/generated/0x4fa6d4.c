#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsRead @ 0x4fa6d4

/* CCD_IsRead() */

undefined8 CCD_IsRead(void)

{
  return 0;
}


static lift_fn_register lift_reg_CCD_IsRead(0x3fa6d4UL, (void *)static_cast<undefined8 (*)()>(&CCD_IsRead));
