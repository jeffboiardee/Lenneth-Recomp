#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Mat4 @ 0x832778

/* cocos2d_Mat4_Mat4(cocos2d::Mat4 const&) */

void __thiscall cocos2d_Mat4_Mat4(Mat4 *self,Mat4 *param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  uVar1 = *(undefined8 *)(((unsigned char *)param_1) + 0x20);
  uVar3 = *(undefined8 *)(((unsigned char *)param_1) + 0x38);
  uVar2 = *(undefined8 *)(((unsigned char *)param_1) + 0x30);
  uVar5 = *(undefined8 *)(((unsigned char *)param_1) + 8);
  uVar4 = *(undefined8 *)param_1;
  uVar7 = *(undefined8 *)(((unsigned char *)param_1) + 0x18);
  uVar6 = *(undefined8 *)(((unsigned char *)param_1) + 0x10);
  *(undefined8 *)(((unsigned char *)self) + 0x28) = *(undefined8 *)(((unsigned char *)param_1) + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = uVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 8) = uVar5;
  *(undefined8 *)self = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = uVar7;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = uVar6;
  return;
}


