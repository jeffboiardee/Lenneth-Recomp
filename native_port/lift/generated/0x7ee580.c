#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPoly @ 0x7ee580

/* cocos2d_DrawNode_drawPoly(cocos2d::Vec2 const*, unsigned int, bool, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawPoly(DrawNode *self,Vec2 *param_1,uint param_2,bool param_3,Color4F *param_4)

{
  long lVar1;
  undefined8 *puVar2;
  void *pvVar3;
  int iVar4;
  undefined8 uVar5;
  int iVar6;
  ulong uVar7;
  int iVar8;
  undefined8 *puVar9;
  ulong uVar10;
  uint uStack_90;
  undefined4 uStack_8c;
  undefined4 local_88;
  undefined8 local_80;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 local_70;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  iVar8 = param_2 * 2;
  if (param_3) {
    iVar6 = *(int *)(((unsigned char *)self) + 0x310);
    iVar4 = *(int *)(((unsigned char *)self) + 0x30c);
  }
  else {
    iVar6 = *(int *)(((unsigned char *)self) + 0x310);
    iVar4 = *(int *)(((unsigned char *)self) + 0x30c);
    iVar8 = iVar8 + -2;
  }
  if (iVar4 < iVar6 + iVar8) {
    iVar6 = iVar8;
    if (iVar8 <= iVar4) {
      iVar6 = iVar4;
    }
    *(int *)(((unsigned char *)self) + 0x30c) = iVar6 + iVar4;
    pvVar3 = realloc(*(void **)(((unsigned char *)self) + 0x318),(long)(iVar6 + iVar4) * 0x14);
    *(void **)(((unsigned char *)self) + 0x318) = pvVar3;
  }
  puVar9 = (undefined8 *)(*(long *)(((unsigned char *)self) + 0x318) + (long)*(int *)(((unsigned char *)self) + 0x310) * 0x14);
  if (param_2 - 1 == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = (ulong)(param_2 - 1);
    uVar10 = uVar7;
    puVar2 = (undefined8 *)param_1;
    do {
      local_80 = *puVar2;
                    /* try { // try from 007ee650 to 007ee65b has its CatchHandler @ 007ee760 */
      cocos2d_Color4B_Color4B((Color4B *)&uStack_78,param_4);
      uStack_74 = 0;
      local_70 = 0;
      uVar5 = puVar2[1];
                    /* try { // try from 007ee668 to 007ee673 has its CatchHandler @ 007ee75c */
      cocos2d_Color4B_Color4B((Color4B *)&uStack_90,param_4);
      uStack_8c = 0;
      local_88 = 0;
      uVar10 = uVar10 - 1;
      *(undefined4 *)(puVar9 + 2) = local_70;
      puVar9[1] = (undefined8)(CONCAT44(uStack_74,uStack_78));
      *puVar9 = (undefined8)(local_80);
      *(undefined4 *)((long)puVar9 + 0x24) = 0;
      *(ulong *)((long)puVar9 + 0x1c) = (ulong)uStack_90;
      *(undefined8 *)((long)puVar9 + 0x14) = uVar5;
      puVar9 = (undefined8 *)(puVar9 + 5);
      puVar2 = (undefined8 *)(puVar2 + 1);
    } while (uVar10 != 0);
  }
  if (param_3) {
    local_80 = *(undefined8 *)(((unsigned char *)param_1) + uVar7 * 8);
                    /* try { // try from 007ee6cc to 007ee6d3 has its CatchHandler @ 007ee758 */
    cocos2d_Color4B_Color4B((Color4B *)&uStack_78,param_4);
    uStack_74 = 0;
    local_70 = 0;
    uVar5 = *(undefined8 *)param_1;
                    /* try { // try from 007ee6e8 to 007ee6ef has its CatchHandler @ 007ee754 */
    cocos2d_Color4B_Color4B((Color4B *)&uStack_90,param_4);
    uStack_8c = 0;
    local_88 = 0;
    *(undefined4 *)(puVar9 + 2) = local_70;
    puVar9[1] = (undefined8)(CONCAT44(uStack_74,uStack_78));
    *puVar9 = (undefined8)(local_80);
    *(undefined4 *)((long)puVar9 + 0x24) = 0;
    *(ulong *)((long)puVar9 + 0x1c) = (ulong)uStack_90;
    *(undefined8 *)((long)puVar9 + 0x14) = uVar5;
  }
  *(int *)(((unsigned char *)self) + 0x310) = *(int *)(((unsigned char *)self) + 0x310) + iVar8;
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawPoly(0x6ee580UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, uint, bool, Color4F *)>(&cocos2d_DrawNode_drawPoly));
