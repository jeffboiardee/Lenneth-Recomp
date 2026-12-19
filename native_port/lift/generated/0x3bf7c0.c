#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator.delete @ 0x3bf7c0

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void thunk_0x3bf7c0(void *param_1)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, param_1);
  return;
}


