#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createTranslation @ 0x833114

/* cocos2d_Mat4_createTranslation(float, float, float, cocos2d::Mat4*) */

void cocos2d_Mat4_createTranslation(float param_1,float param_2,float param_3,Mat4 *param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  uVar1 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x20);
  uVar3 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x38);
  uVar2 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x30);
  uVar5 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 8);
  uVar4 = *(undefined8 *)lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
  uVar7 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x18);
  uVar6 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x10);
  *(undefined8 *)(((unsigned char *)param_4) + 0x28) = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x28);
  *(undefined8 *)(((unsigned char *)param_4) + 0x20) = uVar1;
  *(undefined8 *)(((unsigned char *)param_4) + 0x38) = uVar3;
  *(undefined8 *)(((unsigned char *)param_4) + 0x30) = uVar2;
  *(undefined8 *)(((unsigned char *)param_4) + 8) = uVar5;
  *(undefined8 *)param_4 = uVar4;
  *(undefined8 *)(((unsigned char *)param_4) + 0x18) = uVar7;
  *(undefined8 *)(((unsigned char *)param_4) + 0x10) = uVar6;
  *(float *)(((unsigned char *)param_4) + 0x30) = param_1;
  *(float *)(((unsigned char *)param_4) + 0x34) = param_2;
  *(float *)(((unsigned char *)param_4) + 0x38) = param_3;
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_createTranslation(0x733114UL, (void *)static_cast<void (*)(float, float, float, Mat4 *)>(&cocos2d_Mat4_createTranslation));
