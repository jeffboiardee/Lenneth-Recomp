#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setAdditionalTransform @ 0x802270

/* cocos2d_Node_setAdditionalTransform(cocos2d::Mat4 const*) */

void __thiscall cocos2d_Node_setAdditionalTransform__0x802270(Node *self,Mat4 *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  Mat4 *this_00;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  
  this_00 = (Mat4 *)(*(Mat4 **)(((unsigned char *)self) + 0x140));
  if (param_1 == (Mat4 *)0x0) {
    if (this_00 != (Mat4 *)0x0) {
      lVar2 = *(long *)(((unsigned char *)this_00) + -8);
      if (lVar2 != 0) {
        lVar2 = lVar2 << 6;
        do {
          cocos2d_Mat4_dtor((Mat4 *)(((unsigned char *)this_00) + lVar2 + -0x40));
          lVar2 = lVar2 + -0x40;
        } while (lVar2 != 0);
      }
      operator_delete__(((unsigned char *)this_00) + -8);
    }
    *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  }
  else {
    if (this_00 == (Mat4 *)0x0) {
      puVar1 = (undefined8 *)(operator_new__(0x88));
      this_00 = (Mat4 *)(puVar1 + 1);
      *puVar1 = (undefined8)(2);
                    /* try { // try from 008022ac to 008022b3 has its CatchHandler @ 00802358 */
      cocos2d_Mat4_Mat4(this_00);
                    /* try { // try from 008022b8 to 008022bb has its CatchHandler @ 00802348 */
      cocos2d_Mat4_Mat4((Mat4 *)(puVar1 + 9));
      uVar3 = *(undefined8 *)(((unsigned char *)self) + 0xe4);
      uVar5 = *(undefined8 *)(((unsigned char *)self) + 0xdc);
      uVar4 = *(undefined8 *)(((unsigned char *)self) + 0xd4);
      uVar7 = *(undefined8 *)(((unsigned char *)self) + 0xcc);
      uVar6 = *(undefined8 *)(((unsigned char *)self) + 0xc4);
      uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xbc);
      uVar8 = *(undefined8 *)(((unsigned char *)self) + 0xb4);
      *(Mat4 **)(((unsigned char *)self) + 0x140) = this_00;
      puVar1[0x10] = (undefined8)(*(undefined8 *)(((unsigned char *)self) + 0xec));
      puVar1[0xf] = (undefined8)(uVar3);
      puVar1[0xe] = (undefined8)(uVar5);
      puVar1[0xd] = (undefined8)(uVar4);
      puVar1[0xc] = (undefined8)(uVar7);
      puVar1[0xb] = (undefined8)(uVar6);
      puVar1[10] = (undefined8)(uVar9);
      puVar1[9] = (undefined8)(uVar8);
    }
    uVar3 = *(undefined8 *)(((unsigned char *)param_1) + 0x20);
    uVar5 = *(undefined8 *)(((unsigned char *)param_1) + 0x38);
    uVar4 = *(undefined8 *)(((unsigned char *)param_1) + 0x30);
    uVar7 = *(undefined8 *)(((unsigned char *)param_1) + 8);
    uVar6 = *(undefined8 *)param_1;
    uVar9 = *(undefined8 *)(((unsigned char *)param_1) + 0x18);
    uVar8 = *(undefined8 *)(((unsigned char *)param_1) + 0x10);
    *(undefined8 *)(((unsigned char *)this_00) + 0x28) = *(undefined8 *)(((unsigned char *)param_1) + 0x28);
    *(undefined8 *)(((unsigned char *)this_00) + 0x20) = uVar3;
    *(undefined8 *)(((unsigned char *)this_00) + 0x38) = uVar5;
    *(undefined8 *)(((unsigned char *)this_00) + 0x30) = uVar4;
    *(undefined8 *)(((unsigned char *)this_00) + 8) = uVar7;
    *(undefined8 *)this_00 = uVar6;
    *(undefined8 *)(((unsigned char *)this_00) + 0x18) = uVar9;
    *(undefined8 *)(((unsigned char *)this_00) + 0x10) = uVar8;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
  *(undefined2 *)(((unsigned char *)self) + 0x148) = 0x101;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setAdditionalTransform(0x702270UL, (void *)static_cast<void (*)(Node *, Mat4 *)>(&cocos2d_Node_setAdditionalTransform__0x802270));
