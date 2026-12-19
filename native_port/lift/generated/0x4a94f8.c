#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawTriangles @ 0x4a94f8

/* OnceDrawNode_drawTriangles(cocos2d::V2F_C4B_T2F_Triangle const*, unsigned int) */

void __thiscall
OnceDrawNode_drawTriangles(OnceDrawNode *self,V2F_C4B_T2F_Triangle *param_1,uint param_2)

{
  int iVar1;
  ulong uVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  
  cocos2d_DrawNode_ensureCapacity((DrawNode *)self,param_2 * 3);
  iVar1 = *(int *)(((unsigned char *)self) + 0x2dc);
  if (param_2 != 0) {
    uVar2 = (ulong)param_2;
    puVar3 = (undefined8 *)(*(long *)(((unsigned char *)self) + 0x2e0) + (long)iVar1 * 0x14);
    do {
      uVar4 = *(undefined8 *)(((unsigned char *)param_1) + 0x2c);
      uVar10 = *(undefined8 *)(((unsigned char *)param_1) + 0x18);
      uVar9 = *(undefined8 *)(((unsigned char *)param_1) + 0x10);
      uVar6 = *(undefined8 *)(((unsigned char *)param_1) + 0x28);
      uVar5 = *(undefined8 *)(((unsigned char *)param_1) + 0x20);
      uVar8 = *(undefined8 *)(((unsigned char *)param_1) + 8);
      uVar7 = *(undefined8 *)param_1;
      uVar2 = uVar2 - 1;
      *(undefined8 *)((long)puVar3 + 0x34) = *(undefined8 *)(((unsigned char *)param_1) + 0x34);
      *(undefined8 *)((long)puVar3 + 0x2c) = uVar4;
      puVar3[3] = (undefined8)(uVar10);
      puVar3[2] = (undefined8)(uVar9);
      puVar3[5] = (undefined8)(uVar6);
      puVar3[4] = (undefined8)(uVar5);
      puVar3[1] = (undefined8)(uVar8);
      *puVar3 = (undefined8)(uVar7);
      puVar3 = (undefined8 *)((long)puVar3 + 0x3c);
      param_1 = (decltype(param_1))(((unsigned char *)param_1) + 0x3c);
    } while (uVar2 != 0);
    iVar1 = *(int *)(((unsigned char *)self) + 0x2dc);
  }
  *(uint *)(((unsigned char *)self) + 0x2dc) = iVar1 + param_2 * 3;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x420) = 0x1;
  return;
}


static lift_fn_register lift_reg_OnceDrawNode_drawTriangles(0x3a94f8UL, (void *)static_cast<void (*)(OnceDrawNode *, V2F_C4B_T2F_Triangle *, uint)>(&OnceDrawNode_drawTriangles));
