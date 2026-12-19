#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Matrix4RotationZ @ 0x410fcc

/* ss_Matrix4RotationZ(float*, float) */

void ss_Matrix4RotationZ(float *param_1,float param_2)

{
  float local_18;
  float local_14;
  
  sincosf(param_2,&local_14,&local_18);
  param_1[2] = 0.0;
  param_1[3] = 0.0;
  param_1[6] = 0.0;
  param_1[7] = 0.0;
  param_1[8] = 0.0;
  param_1[9] = 0.0;
  *param_1 = local_18;
  param_1[1] = local_14;
  param_1[0xd] = 0.0;
  param_1[0xe] = 0.0;
  param_1[0xb] = 0.0;
  param_1[0xc] = 0.0;
  param_1[10] = 1.0;
  param_1[4] = -local_14;
  param_1[5] = local_18;
  param_1[0xf] = 1.0;
  return;
}


static lift_fn_register lift_reg_ss_Matrix4RotationZ(0x310fccUL, (void *)static_cast<void (*)(float *, float)>(&ss_Matrix4RotationZ));
