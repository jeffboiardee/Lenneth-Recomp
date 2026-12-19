#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reset @ 0x83e120

/* cocos2d_Director_reset() */

void __thiscall cocos2d_Director_reset(Director *self)

{
  Director *pDVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  pDVar1 = (Director *)(((unsigned char *)self) + 0x140);
  if (*(long **)(((unsigned char *)self) + 0x140) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x140) + 800), *(long **)(((unsigned char *)self) + 0x140));
    lift_icall((void *)(**(long **)((unsigned char *)pDVar1) + 0x330), *(long **)((unsigned char *)pDVar1));
    cocos2d_Ref_release(*(Ref **)pDVar1);
  }
  *(undefined8 *)pDVar1 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(((unsigned char *)self) + 0xb0),*(Event **)(((unsigned char *)self) + 0xe0));
  cocos2d_Scheduler_unscheduleAll(*(Scheduler **)(((unsigned char *)self) + 0xa0));
  if (*(EventDispatcher **)(((unsigned char *)self) + 0xb0) != (EventDispatcher *)0x0) {
    cocos2d_EventDispatcher_removeAllEventListeners(*(EventDispatcher **)(((unsigned char *)self) + 0xb0));
  }
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x158));
  if (puVar3 != *(undefined8 **)(((unsigned char *)self) + 0x160)) {
    do {
      puVar2 = (undefined8 *)(puVar3 + 1);
      cocos2d_Ref_release((Ref *)*puVar3);
      puVar3 = (undefined8 *)(puVar2);
    } while (puVar2 != *(undefined8 **)(((unsigned char *)self) + 0x160));
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x158));
  }
  *(undefined8 **)(((unsigned char *)self) + 0x160) = puVar3;
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x20), self);
  if (*(Ref **)(((unsigned char *)self) + 400) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 400));
    *(undefined8 *)(((unsigned char *)self) + 400) = 0;
  }
  if (*(Ref **)(((unsigned char *)self) + 0x118) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x118));
    *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  }
  if (*(Ref **)(((unsigned char *)self) + 0x120) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x120));
    *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  }
  if (*(Ref **)(((unsigned char *)self) + 0x128) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x128));
    *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  }
  cocos2d_FontFNT_purgeCachedData();
  cocos2d_FontAtlasCache_purgeCachedData();
  cocos2d_FontFreeType_shutdownFreeType();
  cocos2d_DrawPrimitives_free();
  cocos2d_AnimationCache_destroyInstance();
  cocos2d_SpriteFrameCache_destroyInstance();
  cocos2d_GLProgramCache_destroyInstance();
  cocos2d_GLProgramStateCache_destroyInstance();
  cocos2d_FileUtils_destroyInstance();
  cocos2d_AsyncTaskPool_destroyInstance();
  cocos2d_UserDefault_destroyInstance();
  cocos2d_GL_invalidateStateCache();
  cocos2d_RenderState_finalize();
  if (*(TextureCache **)(((unsigned char *)self) + 0xf8) != (TextureCache *)0x0) {
    cocos2d_TextureCache_waitForQuit(*(TextureCache **)(((unsigned char *)self) + 0xf8));
    if (*(Ref **)(((unsigned char *)self) + 0xf8) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0xf8));
      *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_reset(0x73e120UL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_reset));
