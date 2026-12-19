#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createScale @ 0x832e04

/* cocos2d_Mat4_createScale(float, float, float, cocos2d::Mat4*) */

void cocos2d_Mat4_createScale(float param_1,float param_2,float param_3,Mat4 *param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  uVar1 = *(undefined8 *)lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
  uVar3 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x18);
  uVar2 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x10);
  uVar5 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x28);
  uVar4 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x20);
  uVar7 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x38);
  uVar6 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x30);
  *(undefined8 *)(((unsigned char *)param_4) + 8) = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 8);
  *(undefined8 *)param_4 = uVar1;
  *(undefined8 *)(((unsigned char *)param_4) + 0x18) = uVar3;
  *(undefined8 *)(((unsigned char *)param_4) + 0x10) = uVar2;
  *(undefined8 *)(((unsigned char *)param_4) + 0x28) = uVar5;
  *(undefined8 *)(((unsigned char *)param_4) + 0x20) = uVar4;
  *(undefined8 *)(((unsigned char *)param_4) + 0x38) = uVar7;
  *(undefined8 *)(((unsigned char *)param_4) + 0x30) = uVar6;
  *(float *)param_4 = param_1;
  *(float *)(((unsigned char *)param_4) + 0x14) = param_2;
  *(float *)(((unsigned char *)param_4) + 0x28) = param_3;
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_createScale(0x732e04UL, (void *)static_cast<void (*)(float, float, float, Mat4 *)>(&cocos2d_Mat4_createScale));
