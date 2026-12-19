#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPoints @ 0x7ee144

/* cocos2d_DrawNode_drawPoints(cocos2d::Vec2 const*, unsigned int, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawPoints(DrawNode *self,Vec2 *param_1,uint param_2,Color4F *param_3)

{
  uint uVar1;
  uint uVar2;
  long lVar3;
  undefined8 uVar4;
  void *pvVar5;
  undefined8 uVar6;
  undefined8 *puVar7;
  ulong uVar8;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  long local_68;
  
  lVar3 = tpidr_el0;
  local_68 = *(long *)(lVar3 + 0x28);
  uVar2 = *(uint *)(((unsigned char *)self) + 0x2e8);
  if ((int)uVar2 < (int)(*(int *)(((unsigned char *)self) + 0x2ec) + param_2)) {
    uVar1 = param_2;
    if ((int)param_2 <= (int)uVar2) {
      uVar1 = uVar2;
    }
    *(uint *)(((unsigned char *)self) + 0x2e8) = uVar1 + uVar2;
    pvVar5 = realloc(*(void **)(((unsigned char *)self) + 0x2f0),(long)(int)(uVar1 + uVar2) * 0x14);
    *(void **)(((unsigned char *)self) + 0x2f0) = pvVar5;
  }
  uVar4 = (decltype(uVar4))lift_load(&DAT_009e36c0, 0, 8);
  if (param_2 != 0) {
    uVar8 = (ulong)param_2;
    puVar7 = (undefined8 *)(*(long *)(((unsigned char *)self) + 0x2f0) + (long)*(int *)(((unsigned char *)self) + 0x2ec) * 0x14);
    do {
      uVar6 = *(undefined8 *)param_1;
                    /* try { // try from 007ee1e8 to 007ee1f3 has its CatchHandler @ 007ee25c */
      cocos2d_Color4B_Color4B((Color4B *)&uStack_78,param_3);
      uStack_74 = (undefined4)uVar4;
      uStack_70 = (undefined4)((ulong)uVar4 >> 0x20);
      uVar8 = uVar8 - 1;
      param_1 = (Vec2 *)((long)((unsigned char *)param_1) + 8);
      *(undefined4 *)(puVar7 + 2) = uStack_70;
      puVar7[1] = (undefined8)(CONCAT44(uStack_74,uStack_78));
      *puVar7 = (undefined8)(uVar6);
      puVar7 = (undefined8 *)((long)puVar7 + 0x14);
    } while (uVar8 != 0);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x421) = 0x1;
  *(uint *)(((unsigned char *)self) + 0x2ec) = *(int *)(((unsigned char *)self) + 0x2ec) + param_2;
  if (*(long *)(lVar3 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawPoints(0x6ee144UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, uint, Color4F *)>(&cocos2d_DrawNode_drawPoints));
