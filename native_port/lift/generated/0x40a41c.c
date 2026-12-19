#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// get_uv_rotation @ 0x40a41c

/* ss_Player_get_uv_rotation(float*, float*, float, float, float) */

void __thiscall
ss_Player_get_uv_rotation(Player *self,float *param_1,float *param_2,float param_3,float param_4,float param_5)

{
  float fVar1;
  float fVar2;
  float local_48;
  float fStack_44;
  
  fVar1 = *param_1;
  fVar2 = *param_2;
  sincosf(param_5 * 0.017453292,&fStack_44,&local_48);
  *param_1 = (local_48 * (fVar1 - param_3) - fStack_44 * (fVar2 - param_4)) + param_3;
  *param_2 = fStack_44 * (fVar1 - param_3) + local_48 * (fVar2 - param_4) + param_4;
  return;
}


static lift_fn_register lift_reg_ss_Player_get_uv_rotation(0x30a41cUL, (void *)static_cast<void (*)(Player *, float *, float *, float, float, float)>(&ss_Player_get_uv_rotation));
