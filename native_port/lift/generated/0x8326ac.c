#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Mat4 @ 0x8326ac

/* cocos2d_Mat4_Mat4() */

void __thiscall cocos2d_Mat4_Mat4(Mat4 *self)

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
  *(undefined8 *)(((unsigned char *)self) + 0x28) = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = uVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 8) = uVar5;
  *(undefined8 *)self = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = uVar7;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = uVar6;
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_Mat4(0x7326acUL, (void *)static_cast<void (*)(Mat4 *)>(&cocos2d_Mat4_Mat4));
