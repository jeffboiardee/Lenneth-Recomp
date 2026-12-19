#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPoint @ 0x7ee04c

/* cocos2d_DrawNode_drawPoint(cocos2d::Vec2 const&, float, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawPoint(DrawNode *self,Vec2 *param_1,float param_2,Color4F *param_3)

{
  int iVar1;
  long lVar2;
  undefined8 uVar3;
  undefined8 *puVar4;
  void *pvVar5;
  int iVar6;
  undefined4 uStack_68;
  float fStack_64;
  undefined4 local_60;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  iVar6 = *(int *)(((unsigned char *)self) + 0x2ec);
  iVar1 = *(int *)(((unsigned char *)self) + 0x2e8);
  if (iVar6 < iVar1) {
    pvVar5 = *(void **)(((unsigned char *)self) + 0x2f0);
  }
  else {
    iVar6 = iVar1;
    if (iVar1 < 2) {
      iVar6 = 1;
    }
    *(int *)(((unsigned char *)self) + 0x2e8) = iVar6 + iVar1;
    pvVar5 = realloc(*(void **)(((unsigned char *)self) + 0x2f0),(long)(iVar6 + iVar1) * 0x14);
    iVar6 = *(int *)(((unsigned char *)self) + 0x2ec);
    *(void **)(((unsigned char *)self) + 0x2f0) = pvVar5;
  }
  uVar3 = *(undefined8 *)param_1;
                    /* try { // try from 007ee0d8 to 007ee0df has its CatchHandler @ 007ee140 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_68,param_3);
  puVar4 = (undefined8 *)((long)pvVar5 + (long)iVar6 * 0x14);
  local_60 = 0;
  *(undefined4 *)(puVar4 + 2) = 0;
  puVar4[1] = (undefined8)(CONCAT44(param_2,uStack_68));
  *puVar4 = (undefined8)(uVar3);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x421) = 0x1;
  *(int *)(((unsigned char *)self) + 0x2ec) = *(int *)(((unsigned char *)self) + 0x2ec) + 1;
  if (*(long *)(lVar2 + 0x28) != local_58) {
    fStack_64 = param_2;
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawPoint(0x6ee04cUL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, float, Color4F *)>(&cocos2d_DrawNode_drawPoint));
