#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator.delete @ 0x871224

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void lift_delete__0x871224(void *param_1)

{
  lift_delete(param_1);
  return;
}


static lift_fn_register lift_reg_lift_delete__0x871224(0x771224UL, reinterpret_cast<void *>(&lift_delete__0x871224));
