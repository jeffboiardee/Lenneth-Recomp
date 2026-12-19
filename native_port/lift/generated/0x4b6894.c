#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScissorSize @ 0x4b6894

/* ScissorNode_setScissorSize(float, float) */

void __thiscall ScissorNode_setScissorSize(ScissorNode *self,float param_1,float param_2)

{
  *(float *)(((unsigned char *)self) + 0x368) = param_1;
  *(float *)(((unsigned char *)self) + 0x36c) = param_2;
  return;
}


static lift_fn_register lift_reg_ScissorNode_setScissorSize(0x3b6894UL, (void *)static_cast<void (*)(ScissorNode *, float, float)>(&ScissorNode_setScissorSize));
