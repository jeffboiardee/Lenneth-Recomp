#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// sinf @ 0x3bcb20

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

float sinf(float __x)

{
  float fVar1;
  
  fVar1 = (float)lift_icall((void *)&PTR_sinf_00bb1e20, __x);
  return fVar1;
}


static lift_fn_register lift_reg_sinf(0x2bcb20UL, (void *)static_cast<float (*)(float)>(&sinf));
