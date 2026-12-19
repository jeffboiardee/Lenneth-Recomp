#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createRotationX @ 0x832fdc

/* cocos2d_Mat4_createRotationX(float, cocos2d::Mat4*) */

void cocos2d_Mat4_createRotationX(float param_1,Mat4 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  float local_18;
  float local_14;
  
  uVar1 = *(undefined8 *)lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
  uVar3 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x18);
  uVar2 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x10);
  uVar5 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x28);
  uVar4 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x20);
  uVar7 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x38);
  uVar6 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x30);
  *(undefined8 *)(((unsigned char *)param_2) + 8) = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 8);
  *(undefined8 *)param_2 = uVar1;
  *(undefined8 *)(((unsigned char *)param_2) + 0x18) = uVar3;
  *(undefined8 *)(((unsigned char *)param_2) + 0x10) = uVar2;
  *(undefined8 *)(((unsigned char *)param_2) + 0x28) = uVar5;
  *(undefined8 *)(((unsigned char *)param_2) + 0x20) = uVar4;
  *(undefined8 *)(((unsigned char *)param_2) + 0x38) = uVar7;
  *(undefined8 *)(((unsigned char *)param_2) + 0x30) = uVar6;
  sincosf(param_1,&local_14,&local_18);
  *(float *)(((unsigned char *)param_2) + 0x14) = local_18;
  *(float *)(((unsigned char *)param_2) + 0x18) = local_14;
  *(float *)(((unsigned char *)param_2) + 0x24) = -local_14;
  *(float *)(((unsigned char *)param_2) + 0x28) = local_18;
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_createRotationX(0x732fdcUL, (void *)static_cast<void (*)(float, Mat4 *)>(&cocos2d_Mat4_createRotationX));
