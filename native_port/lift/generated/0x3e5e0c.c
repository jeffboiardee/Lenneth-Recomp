#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetOffset @ 0x3e5e0c

/* CSprSSBP_SetOffset(float, float) */

undefined8 __thiscall CSprSSBP_SetOffset(CSprSSBP *self,float param_1,float param_2)

{
  *(float *)(((unsigned char *)self) + 0x94) = param_1;
  *(float *)(((unsigned char *)self) + 0x98) = param_2;
  return 1;
}


static lift_fn_register lift_reg_CSprSSBP_SetOffset(0x2e5e0cUL, (void *)static_cast<undefined8 (*)(CSprSSBP *, float, float)>(&CSprSSBP_SetOffset));
