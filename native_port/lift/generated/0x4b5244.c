#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setControllerAutoScroll @ 0x4b5244

/* ScrollModule_setControllerAutoScroll(float, float) */

void __thiscall
ScrollModule_setControllerAutoScroll(ScrollModule *self,float param_1,float param_2)

{
  float fVar1;
  
  fVar1 = -param_2;
  if (0.0 <= param_2) {
    fVar1 = param_2;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0xfc) = 0x1;
  *(float *)(((unsigned char *)self) + 0xf4) = param_1;
  *(float *)(((unsigned char *)self) + 0xf8) = fVar1;
  return;
}


static lift_fn_register lift_reg_ScrollModule_setControllerAutoScroll(0x3b5244UL, (void *)static_cast<void (*)(ScrollModule *, float, float)>(&ScrollModule_setControllerAutoScroll));
