#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// BindTouch @ 0x3e7dac

/* CSprSSBP_StInfoSSAE_BindTouch(int, int, float) */

void CSprSSBP_StInfoSSAE_BindTouch(int param_1,int param_2,float param_3)

{
  float fVar1;
  
  fVar1 = 64.0;
  if (param_3 != 0.0) {
    fVar1 = param_3;
  }
  *(undefined2 *)((ulong)(uint)param_1 + 5) = 0x101;
  *(float *)((ulong)(uint)param_1 + 8) = fVar1;
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_BindTouch(0x2e7dacUL, (void *)static_cast<void (*)(int, int, float)>(&CSprSSBP_StInfoSSAE_BindTouch));
