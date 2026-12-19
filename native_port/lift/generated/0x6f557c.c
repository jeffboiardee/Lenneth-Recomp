#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit @ 0x6f557c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit
               (undefined8 param_1,undefined8 param_2,int param_3,int param_4)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  Director *self;
  GLProgramCache *this_00;
  GLView *pGVar5;
  Application *this_01;
  ulong local_a0;
  undefined8 uStack_98;
  char *local_90;
  alignas(8) unsigned char local_88[0x40];
  undefined7 uStack_87;
  char local_80;
  undefined3 uStack_7f;
  undefined4 local_7c;
  void *local_78;
  byte local_60;
  void *local_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  self = (Director *)cocos2d_Director_getInstance();
  if (*(long *)(((unsigned char *)self) + 0xf0) == 0) {
    local_78 = (void *)0x0;
    lift_store(&local_88, 0x16);
    uStack_87 = (decltype(uStack_87))lift_load(&s_Android_app_00a1c4d9, 0, 7);
    local_80 = CONCAT31(0x707061,(&s_Android_app_00a1c4d9)[7]);
    local_7c = 0;
    pGVar5 = (GLView *)cocos2d_GLViewImpl_create((void *)&local_88);
    if (((byte)lift_load(&local_88, 0, 1) & 1) != 0) {
      lift_delete(local_78);
    }
    lift_icall((void *)(*(long *)((unsigned char *)pGVar5) + 0x50), (float)param_3,(float)param_4,pGVar5);
    cocos2d_Director_setOpenGLView(self,pGVar5);
    this_01 = (Application *)cocos2d_Application_getInstance();
    cocos2d_Application_run(this_01);
  }
  else {
    cocos2d_GL_invalidateStateCache();
    this_00 = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
    cocos2d_GLProgramCache_reloadDefaultGLPrograms(this_00);
    cocos2d_DrawPrimitives_init();
    cocos2d_VolatileTextureMgr_reloadAllTextures();
    local_90 = (char *)(lift_new(0x20));
    uStack_98 = (decltype(uStack_98))lift_load(&_UNK_00a1c208, 0, 8);
    local_a0 = (decltype(local_a0))lift_load(&_DAT_00a1c200, 0, 8);
    uVar4 = (decltype(uVar4))lift_load(&s_event_renderer_recreated_00a1ac91, 16, 8);
    uVar3 = (decltype(uVar3))lift_load(&s_event_renderer_recreated_00a1ac91, 8, 8);
    uVar2 = (decltype(uVar2))lift_load(&s_event_renderer_recreated_00a1ac91, 0, 8);
    local_90[0x18] = '\0';
    *(undefined8 *)(local_90 + 0x10) = uVar4;
    *(undefined8 *)(local_90 + 8) = uVar3;
    *(undefined8 *)local_90 = uVar2;
    cocos2d_EventCustom_EventCustom(&local_88,(void *)&local_a0);
    if ((local_a0 & 1) != 0) {
      lift_delete(local_90);
    }
    cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(((unsigned char *)self) + 0xb0),(Event *)&local_88);
    cocos2d_Director_setGLDefaultValues(self);
    lift_store(&local_88, (uint64_t)(SUB81((*(unsigned char **)&PTR_vtable_00bc43c0) + 0x10,0)));
    uStack_87 = (undefined7)((ulong)((*(unsigned char **)&PTR_vtable_00bc43c0) + 0x10) >> 8);
    if ((local_60 & 1) != 0) {
      lift_delete(local_50);
    }
    cocos2d_Event_dtor((Event *)&local_88);
  }
  cocos2d_network__preloadJavaDownloaderClass();
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit(0x5f557cUL, (void *)static_cast<void (*)(undefined8, undefined8, int, int)>(&Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit));
