#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator.delete @ 0x8472e4

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void lift_delete__0x8472e4(void *param_1)

{
  lift_delete(param_1);
  return;
}


static lift_fn_register lift_reg_lift_delete__0x8472e4(0x7472e4UL, reinterpret_cast<void *>(&lift_delete__0x8472e4));
