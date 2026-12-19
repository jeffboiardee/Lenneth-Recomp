#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Matrix4RotationY @ 0x410f60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_Matrix4RotationY(float*, float) */

void ss_Matrix4RotationY(float *param_1,float param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  float local_18;
  float local_14;
  
  sincosf(param_2,&local_14,&local_18);
  uVar2 = (decltype(uVar2))lift_load(&_UNK_009ca498, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009ca490, 0, 8);
  param_1[8] = local_14;
  param_1[1] = 0.0;
  param_1[7] = 0.0;
  param_1[9] = 0.0;
  param_1[0xd] = 0.0;
  param_1[0xe] = 0.0;
  param_1[0xb] = 0.0;
  param_1[0xc] = 0.0;
  *param_1 = local_18;
  param_1[10] = local_18;
  param_1[2] = -local_14;
  *(undefined8 *)(param_1 + 5) = uVar2;
  *(undefined8 *)(param_1 + 3) = uVar1;
  param_1[0xf] = 1.0;
  return;
}


static lift_fn_register lift_reg_ss_Matrix4RotationY(0x310f60UL, (void *)static_cast<void (*)(float *, float)>(&ss_Matrix4RotationY));
