#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initGLView @ 0x87d594

/* cocos2d_Renderer_initGLView() */

void __thiscall cocos2d_Renderer_initGLView__0x87d594(Renderer *self)

{
  long lVar1;
  undefined8 uVar2;
  long lVar3;
  ulong uVar4;
  code *pcVar5;
    alignas(8) unsigned char frame_88[0x18];
  undefined **local_70;
  Renderer *pRStack_68;
  undefined ***local_50;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lift_string_lift_string(((lift_string *)frame_88),"event_renderer_recreated");
  local_70 = (undefined **)&PTR_LAB_00b9b760;
                    /* try { // try from 0087d5dc to 0087d5e7 has its CatchHandler @ 0087d6a0 */
  pRStack_68 = (Renderer *)(self);
  local_50 = &local_70;
  uVar2 = (undefined8)cocos2d_EventListenerCustom_create((void *)((lift_string *)frame_88),(function *)&local_70);
  *(undefined8 *)(((unsigned char *)self) + 0x1b00c0) = uVar2;
  if (&local_70 == local_50) {
    pcVar5 = (code *)(*local_50)[4];
  }
  else {
    if (local_50 == (undefined ***)0x0) goto LAB_0087d620;
    pcVar5 = (code *)(*local_50)[5];
  }
  lift_fcall((unsigned long)((unsigned long)pcVar5));
LAB_0087d620:
  if (((byte)((unsigned char *)frame_88)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_88 + 0x10))));
  }
  lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
  cocos2d_EventDispatcher_addEventListenerWithFixedPriority(*(EventDispatcher **)(lVar3 + 0xb0),*(EventListener **)(((unsigned char *)self) + 0x1b00c0),-1);
  cocos2d_Configuration_getInstance();
  uVar4 = (decltype(uVar4))cocos2d_Configuration_supportsShareableVAO();
  if ((uVar4 & 1) == 0) {
    glGenBuffers(2,((unsigned char *)self) + 0x1b007c);
  }
  else {
    cocos2d_Renderer_setupVBOAndVAO(self);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1b0098) = 0x1;
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_initGLView(0x77d594UL, (void *)static_cast<void (*)(Renderer *)>(&cocos2d_Renderer_initGLView__0x87d594));
