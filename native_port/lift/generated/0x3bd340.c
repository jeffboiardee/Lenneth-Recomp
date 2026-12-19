#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator.new @ 0x3bd340

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * lift_new__0x3bd340(ulong param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)lift_icall((void *)&PTR_operator_new_00bb2230, param_1);
  return pvVar1;
}


static lift_fn_register lift_reg_lift_new__0x3bd340(0x2bd340UL, reinterpret_cast<void *>(&lift_new__0x3bd340));
