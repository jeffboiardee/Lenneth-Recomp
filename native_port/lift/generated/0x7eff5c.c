#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawTriangle @ 0x7eff5c

/* cocos2d_DrawNode_drawTriangle(cocos2d::Vec2 const&, cocos2d::Vec2 const&, cocos2d::Vec2 const&,
   cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawTriangle(DrawNode *self,Vec2 *param_1,Vec2 *param_2,Vec2 *param_3,Color4F *param_4)

{
  int iVar1;
  long lVar2;
  void *pvVar3;
  int iVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  undefined8 uVar7;
  undefined4 local_4c;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  iVar1 = *(int *)(((unsigned char *)self) + 0x2d8);
  if (iVar1 < *(int *)(((unsigned char *)self) + 0x2dc) + 3) {
    iVar4 = iVar1;
    if (iVar1 < 4) {
      iVar4 = 3;
    }
    *(int *)(((unsigned char *)self) + 0x2d8) = iVar4 + iVar1;
    pvVar3 = realloc(*(void **)(((unsigned char *)self) + 0x2e0),(long)(iVar4 + iVar1) * 0x14);
    *(void **)(((unsigned char *)self) + 0x2e0) = pvVar3;
  }
  cocos2d_Color4B_Color4B((Color4B *)&local_4c,param_4);
  uVar5 = *(undefined8 *)param_2;
  uVar7 = *(undefined8 *)param_3;
  puVar6 = (undefined8 *)(*(long *)(((unsigned char *)self) + 0x2e0) + (long)*(int *)(((unsigned char *)self) + 0x2dc) * 0x14);
  *puVar6 = (undefined8)(*(undefined8 *)param_1);
  *(undefined4 *)(puVar6 + 1) = local_4c;
  *(undefined8 *)((long)puVar6 + 0xc) = 0;
  *(undefined8 *)((long)puVar6 + 0x14) = uVar5;
  *(undefined4 *)((long)puVar6 + 0x1c) = local_4c;
  puVar6[4] = (undefined8)(0);
  puVar6[5] = (undefined8)(uVar7);
  *(undefined4 *)(puVar6 + 6) = local_4c;
  *(undefined8 *)((long)puVar6 + 0x34) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x420) = 0x1;
  *(int *)(((unsigned char *)self) + 0x2dc) = *(int *)(((unsigned char *)self) + 0x2dc) + 3;
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawTriangle(0x6eff5cUL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, Vec2 *, Vec2 *, Color4F *)>(&cocos2d_DrawNode_drawTriangle));
