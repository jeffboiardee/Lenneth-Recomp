#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setAdditionalTransform @ 0x802150

/* cocos2d_Node_setAdditionalTransform(cocos2d::AffineTransform const&) */

void __thiscall cocos2d_Node_setAdditionalTransform(Node *self,AffineTransform *param_1)

{
  long lVar1;
  undefined8 *puVar2;
  Mat4 *this_00;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  cocos2d_Mat4_Mat4((Mat4 *)&local_88);
                    /* try { // try from 00802184 to 0080219f has its CatchHandler @ 0080225c */
  cocos2d_CGAffineToGL(param_1,(float *)&local_88);
  this_00 = (Mat4 *)(*(Mat4 **)(((unsigned char *)self) + 0x140));
  if (this_00 == (Mat4 *)0x0) {
    puVar2 = (undefined8 *)(operator_new__(0x88));
    this_00 = (Mat4 *)(puVar2 + 1);
    *puVar2 = (undefined8)(2);
                    /* try { // try from 008021b0 to 008021b7 has its CatchHandler @ 0080224c */
    cocos2d_Mat4_Mat4(this_00);
                    /* try { // try from 008021bc to 008021c3 has its CatchHandler @ 0080223c */
    cocos2d_Mat4_Mat4((Mat4 *)(puVar2 + 9));
    uVar3 = *(undefined8 *)(((unsigned char *)self) + 0xd4);
    uVar5 = *(undefined8 *)(((unsigned char *)self) + 0xec);
    uVar4 = *(undefined8 *)(((unsigned char *)self) + 0xe4);
    uVar7 = *(undefined8 *)(((unsigned char *)self) + 0xbc);
    uVar6 = *(undefined8 *)(((unsigned char *)self) + 0xb4);
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xcc);
    uVar8 = *(undefined8 *)(((unsigned char *)self) + 0xc4);
    *(Mat4 **)(((unsigned char *)self) + 0x140) = this_00;
    puVar2[0xe] = (undefined8)(*(undefined8 *)(((unsigned char *)self) + 0xdc));
    puVar2[0xd] = (undefined8)(uVar3);
    puVar2[0x10] = (undefined8)(uVar5);
    puVar2[0xf] = (undefined8)(uVar4);
    puVar2[10] = (undefined8)(uVar7);
    puVar2[9] = (undefined8)(uVar6);
    puVar2[0xc] = (undefined8)(uVar9);
    puVar2[0xb] = (undefined8)(uVar8);
  }
  *(undefined8 *)(((unsigned char *)this_00) + 0x28) = uStack_60;
  *(undefined8 *)(((unsigned char *)this_00) + 0x20) = local_68;
  *(undefined8 *)(((unsigned char *)this_00) + 0x38) = uStack_50;
  *(undefined8 *)(((unsigned char *)this_00) + 0x30) = local_58;
  *(undefined8 *)(((unsigned char *)this_00) + 8) = uStack_80;
  *(undefined8 *)this_00 = local_88;
  *(undefined8 *)(((unsigned char *)this_00) + 0x18) = uStack_70;
  *(undefined8 *)(((unsigned char *)this_00) + 0x10) = local_78;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
  *(undefined2 *)(((unsigned char *)self) + 0x148) = 0x101;
  cocos2d_Mat4_dtor((Mat4 *)&local_88);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_Node_setAdditionalTransform_702150(0x702150UL, (void *)static_cast<void (*)(Node *, AffineTransform *)>(&cocos2d_Node_setAdditionalTransform));
