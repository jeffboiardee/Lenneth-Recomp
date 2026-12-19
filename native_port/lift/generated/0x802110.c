#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setNodeToParentTransform @ 0x802110

/* cocos2d_Node_setNodeToParentTransform(cocos2d::Mat4 const&) */

void __thiscall cocos2d_Node_setNodeToParentTransform(Node *self,Mat4 *param_1)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  
  uVar3 = *(undefined8 *)(((unsigned char *)param_1) + 8);
  uVar2 = *(undefined8 *)param_1;
  uVar5 = *(undefined8 *)(((unsigned char *)param_1) + 0x18);
  uVar4 = *(undefined8 *)(((unsigned char *)param_1) + 0x10);
  uVar7 = *(undefined8 *)(((unsigned char *)param_1) + 0x28);
  uVar6 = *(undefined8 *)(((unsigned char *)param_1) + 0x20);
  uVar9 = *(undefined8 *)(((unsigned char *)param_1) + 0x38);
  uVar8 = *(undefined8 *)(((unsigned char *)param_1) + 0x30);
  lVar1 = *(long *)(((unsigned char *)self) + 0x140);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xec) = uVar9;
  *(undefined8 *)(((unsigned char *)self) + 0xe4) = uVar8;
  *(undefined8 *)(((unsigned char *)self) + 0xdc) = uVar7;
  *(undefined8 *)(((unsigned char *)self) + 0xd4) = uVar6;
  *(undefined8 *)(((unsigned char *)self) + 0xcc) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0xc4) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0xbc) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0xb4) = uVar2;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x149) = 0x1;
  if (lVar1 != 0) {
    uVar2 = *(undefined8 *)(((unsigned char *)param_1) + 0x20);
    uVar4 = *(undefined8 *)(((unsigned char *)param_1) + 0x38);
    uVar3 = *(undefined8 *)(((unsigned char *)param_1) + 0x30);
    uVar6 = *(undefined8 *)(((unsigned char *)param_1) + 8);
    uVar5 = *(undefined8 *)param_1;
    uVar8 = *(undefined8 *)(((unsigned char *)param_1) + 0x18);
    uVar7 = *(undefined8 *)(((unsigned char *)param_1) + 0x10);
    *(undefined8 *)(lVar1 + 0x68) = *(undefined8 *)(((unsigned char *)param_1) + 0x28);
    *(undefined8 *)(lVar1 + 0x60) = uVar2;
    *(undefined8 *)(lVar1 + 0x78) = uVar4;
    *(undefined8 *)(lVar1 + 0x70) = uVar3;
    *(undefined8 *)(lVar1 + 0x48) = uVar6;
    *(undefined8 *)(lVar1 + 0x40) = uVar5;
    *(undefined8 *)(lVar1 + 0x58) = uVar8;
    *(undefined8 *)(lVar1 + 0x50) = uVar7;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setNodeToParentTransform(0x702110UL, (void *)static_cast<void (*)(Node *, Mat4 *)>(&cocos2d_Node_setNodeToParentTransform));
