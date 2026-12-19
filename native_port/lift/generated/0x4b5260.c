#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setForceScroll @ 0x4b5260

/* ScrollModule_setForceScroll(float) */

void __thiscall ScrollModule_setForceScroll(ScrollModule *self,float param_1)

{
  float fVar1;
  
  fVar1 = -param_1;
  if (0.0 <= param_1) {
    fVar1 = param_1;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0xfc) = 0x1;
  *(float *)(((unsigned char *)self) + 0xf4) = param_1;
  *(float *)(((unsigned char *)self) + 0xf8) = fVar1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x103) = 0x1;
  return;
}


static lift_fn_register lift_reg_ScrollModule_setForceScroll(0x3b5260UL, (void *)static_cast<void (*)(ScrollModule *, float)>(&ScrollModule_setForceScroll));
