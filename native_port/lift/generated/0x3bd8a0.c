#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator.new @ 0x3bd8a0

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * lift_new(ulong param_1,nothrow_t *param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)lift_icall((void *)&PTR_operator_new_00bb24e0, param_1, param_2);
  return pvVar1;
}


