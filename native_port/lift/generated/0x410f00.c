#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Matrix4RotationX @ 0x410f00

/* ss_Matrix4RotationX(float*, float) */

void ss_Matrix4RotationX(float *param_1,float param_2)

{
  float local_28;
  float fStack_24;
  
  *param_1 = 1.0;
  sincosf(param_2,&fStack_24,&local_28);
  param_1[3] = 0.0;
  param_1[4] = 0.0;
  param_1[1] = 0.0;
  param_1[2] = 0.0;
  param_1[7] = 0.0;
  param_1[8] = 0.0;
  param_1[5] = local_28;
  param_1[6] = fStack_24;
  param_1[0xd] = 0.0;
  param_1[0xe] = 0.0;
  param_1[0xb] = 0.0;
  param_1[0xc] = 0.0;
  param_1[9] = -fStack_24;
  param_1[10] = local_28;
  param_1[0xf] = 1.0;
  return;
}


static lift_fn_register lift_reg_ss_Matrix4RotationX(0x310f00UL, (void *)static_cast<void (*)(float *, float)>(&ss_Matrix4RotationX));
