#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPoints @ 0x7ee260

/* cocos2d_DrawNode_drawPoints(cocos2d::Vec2 const*, unsigned int, float, cocos2d::Color4F const&)
    */

void __thiscall
cocos2d_DrawNode_drawPoints(DrawNode *self,Vec2 *param_1,uint param_2,float param_3,Color4F *param_4)

{
  uint uVar1;
  uint uVar2;
  long lVar3;
  void *pvVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  ulong uVar7;
  undefined4 uStack_78;
  float fStack_74;
  undefined4 local_70;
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
    pvVar4 = realloc(*(void **)(((unsigned char *)self) + 0x2f0),(long)(int)(uVar1 + uVar2) * 0x14);
    *(void **)(((unsigned char *)self) + 0x2f0) = pvVar4;
  }
  if (param_2 != 0) {
    uVar7 = (ulong)param_2;
    puVar6 = (undefined8 *)(*(long *)(((unsigned char *)self) + 0x2f0) + (long)*(int *)(((unsigned char *)self) + 0x2ec) * 0x14);
    do {
      uVar5 = *(undefined8 *)param_1;
                    /* try { // try from 007ee300 to 007ee30b has its CatchHandler @ 007ee374 */
      cocos2d_Color4B_Color4B((Color4B *)&uStack_78,param_4);
      local_70 = 0;
      uVar7 = uVar7 - 1;
      *(undefined4 *)(puVar6 + 2) = 0;
      puVar6[1] = (undefined8)(CONCAT44(param_3,uStack_78));
      *puVar6 = (undefined8)(uVar5);
      param_1 = (Vec2 *)((long)((unsigned char *)param_1) + 8);
      puVar6 = (undefined8 *)((long)puVar6 + 0x14);
      fStack_74 = param_3;
    } while (uVar7 != 0);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x421) = 0x1;
  *(uint *)(((unsigned char *)self) + 0x2ec) = *(int *)(((unsigned char *)self) + 0x2ec) + param_2;
  if (*(long *)(lVar3 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawPoints(0x6ee260UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, uint, float, Color4F *)>(&cocos2d_DrawNode_drawPoints));
