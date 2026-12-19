#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScissorPosition @ 0x4b6888

/* ScissorNode_setScissorPosition(float, float) */

void __thiscall ScissorNode_setScissorPosition(ScissorNode *self,float param_1,float param_2)

{
  *(float *)(((unsigned char *)self) + 0x360) = param_1;
  *(float *)(((unsigned char *)self) + 0x364) = param_2;
  return;
}


static lift_fn_register lift_reg_ScissorNode_setScissorPosition(0x3b6888UL, (void *)static_cast<void (*)(ScissorNode *, float, float)>(&ScissorNode_setScissorPosition));
