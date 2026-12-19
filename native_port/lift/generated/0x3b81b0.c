#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// cosf @ 0x3b81b0

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

float cosf(float __x)

{
  float fVar1;
  
  fVar1 = (float)lift_icall((void *)&PTR_cosf_00baf968, __x);
  return fVar1;
}


static lift_fn_register lift_reg_cosf(0x2b81b0UL, (void *)static_cast<float (*)(float)>(&cosf));
