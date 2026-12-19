#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawLine @ 0x7ee378

/* cocos2d_DrawNode_drawLine(cocos2d::Vec2 const&, cocos2d::Vec2 const&, cocos2d::Color4F const&)
    */

void __thiscall
cocos2d_DrawNode_drawLine(DrawNode *self,Vec2 *param_1,Vec2 *param_2,Color4F *param_3)

{
  int iVar1;
  long lVar2;
  void *pvVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  int iVar6;
  uint auStack_80 [4];
  undefined8 local_70;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 local_60;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  iVar6 = *(int *)(((unsigned char *)self) + 0x310);
  iVar1 = *(int *)(((unsigned char *)self) + 0x30c);
  if (iVar1 < iVar6 + 2) {
    iVar6 = iVar1;
    if (iVar1 < 3) {
      iVar6 = 2;
    }
    *(int *)(((unsigned char *)self) + 0x30c) = iVar6 + iVar1;
    pvVar3 = realloc(*(void **)(((unsigned char *)self) + 0x318),(long)(iVar6 + iVar1) * 0x14);
    iVar6 = *(int *)(((unsigned char *)self) + 0x310);
    *(void **)(((unsigned char *)self) + 0x318) = pvVar3;
  }
  else {
    pvVar3 = *(void **)(((unsigned char *)self) + 0x318);
  }
  local_70 = *(undefined8 *)param_1;
                    /* try { // try from 007ee40c to 007ee413 has its CatchHandler @ 007ee4a4 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_68,param_3);
  uStack_64 = 0;
  local_60 = 0;
  uVar4 = *(undefined8 *)param_2;
                    /* try { // try from 007ee428 to 007ee42f has its CatchHandler @ 007ee4a0 */
  cocos2d_Color4B_Color4B((Color4B *)auStack_80,param_3);
  puVar5 = (undefined8 *)((long)pvVar3 + (long)iVar6 * 0x14);
  auStack_80[1] = 0;
  auStack_80[2] = 0;
  *(undefined4 *)(puVar5 + 2) = local_60;
  puVar5[1] = (undefined8)(CONCAT44(uStack_64,uStack_68));
  *puVar5 = (undefined8)(local_70);
  *(undefined4 *)((long)puVar5 + 0x24) = 0;
  *(ulong *)((long)puVar5 + 0x1c) = (ulong)auStack_80[0];
  *(undefined8 *)((long)puVar5 + 0x14) = uVar4;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x422) = 0x1;
  *(int *)(((unsigned char *)self) + 0x310) = *(int *)(((unsigned char *)self) + 0x310) + 2;
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawLine(0x6ee378UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, Vec2 *, Color4F *)>(&cocos2d_DrawNode_drawLine));
