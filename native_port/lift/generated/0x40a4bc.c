#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// set_InstanceRotation @ 0x40a4bc

/* ss_Player_set_InstanceRotation(float, float, float) */

void __thiscall
ss_Player_set_InstanceRotation(Player *self,float param_1,float param_2,float param_3)

{
  *(float *)(((unsigned char *)self) + 0x1764) = param_1;
  *(float *)(((unsigned char *)self) + 0x1768) = param_2;
  *(float *)(((unsigned char *)self) + 0x176c) = param_3;
  return;
}


static lift_fn_register lift_reg_ss_Player_set_InstanceRotation(0x30a4bcUL, (void *)static_cast<void (*)(Player *, float, float, float)>(&ss_Player_set_InstanceRotation));
