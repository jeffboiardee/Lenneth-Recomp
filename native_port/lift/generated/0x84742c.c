#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator.delete @ 0x84742c

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void lift_delete__0x84742c(void *param_1)

{
  lift_delete(param_1);
  return;
}


static lift_fn_register lift_reg_lift_delete__0x84742c(0x74742cUL, reinterpret_cast<void *>(&lift_delete__0x84742c));
