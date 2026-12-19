#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// rand @ 0x3cca50

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int rand(void)

{
  int iVar1;
  
  iVar1 = lift_icall((void *)&PTR_rand_00bb9db8);
  return iVar1;
}


static lift_fn_register lift_reg_rand(0x2cca50UL, (void *)static_cast<int (*)()>(&rand));
