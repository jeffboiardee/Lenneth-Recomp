#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// Node @ 0x7fe070

/* cocos2d_Node_Node() */

void __thiscall cocos2d_Node_Node__0x7fe070(Node *self)

{
  undefined2 uVar1;
  undefined *puVar2;
  long lVar3;
  Ref *pRVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc31f0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x14) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc) = 0;
  *(undefined **)self = puVar2 + 0x10;
                    /* try { // try from 007fe0ac to 007fe0b3 has its CatchHandler @ 007fe250 */
  cocos2d_Quaternion_Quaternion((Quaternion *)(((unsigned char *)self) + 0x1c));
  uVar5 = (decltype(uVar5))NEON_fmov(0x3f800000,4);
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x46) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2c) = uVar5;
  *(undefined4 *)(((unsigned char *)self) + 0x34) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
                    /* try { // try from 007fe0d8 to 007fe0f7 has its CatchHandler @ 007fe258 */
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x68),(Size *)lift_load(&PTR_ZERO_00bc2620, 0, 8));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x70) = 0x1;
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0x74));
                    /* try { // try from 007fe0fc to 007fe103 has its CatchHandler @ 007fe240 */
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0xb4));
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x1;
                    /* try { // try from 007fe110 to 007fe117 has its CatchHandler @ 007fe230 */
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0xf8));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x148) = 0x100;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x188) = 0xffffffff;
                    /* try { // try from 007fe140 to 007fe14f has its CatchHandler @ 007fe228 */
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 400),"");
  *(undefined4 *)(((unsigned char *)self) + 0x1e0) = 0x100;
  puVar2 = (decltype(puVar2))lift_load(&PTR_WHITE_00bc3bb8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x1b0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1b8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1e4) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x1e8) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x1f0) = 0xffff;
  uVar1 = *(undefined2 *)puVar2;
  ((unsigned char *)self)[500] = *(unsigned char *)(puVar2 + 2);
  *(undefined2 *)(((unsigned char *)self) + 0x1f2) = uVar1;
  uVar1 = *(undefined2 *)puVar2;
  ((unsigned char *)self)[0x1f7] = *(unsigned char *)(puVar2 + 2);
  *(undefined2 *)(((unsigned char *)self) + 0x1f5) = uVar1;
  *(undefined4 *)(((unsigned char *)self) + 0x1f8) = 0x10000;
  *(undefined8 *)(((unsigned char *)self) + 0x220) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x250) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x280) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2b0) = 0;
                    /* try { // try from 007fe1b4 to 007fe1e7 has its CatchHandler @ 007fe274 */
  lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
  *(long *)(((unsigned char *)self) + 0x180) = lVar3;
  pRVar4 = (Ref *)(*(Ref **)(lVar3 + 0xa8));
  *(Ref **)(((unsigned char *)self) + 0x1d0) = pRVar4;
  cocos2d_Ref_retain(pRVar4);
  pRVar4 = (Ref *)(*(Ref **)(*(long *)(((unsigned char *)self) + 0x180) + 0xa0));
  *(Ref **)(((unsigned char *)self) + 0x1c8) = pRVar4;
  cocos2d_Ref_retain(pRVar4);
  pRVar4 = (Ref *)(*(Ref **)(*(long *)(((unsigned char *)self) + 0x180) + 0xb0));
  *(Ref **)(((unsigned char *)self) + 0x1d8) = pRVar4;
  cocos2d_Ref_retain(pRVar4);
  puVar2 = (decltype(puVar2))lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
  uVar5 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x20);
  uVar7 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x38);
  uVar6 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x30);
  uVar9 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 8);
  uVar8 = *(undefined8 *)lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
  uVar11 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x18);
  uVar10 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x10);
  *(undefined8 *)(((unsigned char *)self) + 0x120) = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0x118) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = uVar7;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = uVar6;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = uVar9;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = uVar8;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = uVar11;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = uVar10;
  uVar5 = *(undefined8 *)(puVar2 + 0x20);
  uVar7 = *(undefined8 *)(puVar2 + 0x38);
  uVar6 = *(undefined8 *)(puVar2 + 0x30);
  uVar9 = *(undefined8 *)(puVar2 + 8);
  uVar8 = *(undefined8 *)puVar2;
  uVar11 = *(undefined8 *)(puVar2 + 0x18);
  uVar10 = *(undefined8 *)(puVar2 + 0x10);
  *(undefined8 *)(((unsigned char *)self) + 0xdc) = *(undefined8 *)(puVar2 + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0xd4) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0xec) = uVar7;
  *(undefined8 *)(((unsigned char *)self) + 0xe4) = uVar6;
  *(undefined8 *)(((unsigned char *)self) + 0xbc) = uVar9;
  *(undefined8 *)(((unsigned char *)self) + 0xb4) = uVar8;
  *(undefined8 *)(((unsigned char *)self) + 0xcc) = uVar11;
  *(undefined8 *)(((unsigned char *)self) + 0xc4) = uVar10;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_Node(0x6fe070UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_Node__0x7fe070));
