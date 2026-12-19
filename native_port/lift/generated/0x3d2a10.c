#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator.new[] @ 0x3d2a10

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * operator_new__(ulong param_1,nothrow_t *param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)lift_icall((void *)&PTR_operator_new___00bbcd98, param_1, param_2);
  return pvVar1;
}


