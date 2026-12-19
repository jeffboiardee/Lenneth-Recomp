#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x86e048

/* lift_c_cocos2d_GLProgramCache_init() */

undefined8 __thiscall cocos2d_GLProgramCache_init(GLProgramCache *self) LIFT_C_LABEL("cocos2d_GLProgramCache_init");
/* lift_c_cocos2d_GLProgramCache_init() */

undefined8 __thiscall cocos2d_GLProgramCache_init(GLProgramCache *self)

{
  long lVar1;
  EventListener *pEVar2;
  long lVar3;
  code *pcVar4;
    alignas(8) unsigned char frame_88[0x18];
  undefined **local_70;
  GLProgramCache *pGStack_68;
  undefined ***local_50;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_GLProgramCache_loadDefaultGLPrograms(self);
  lift_string_lift_string(((lift_string *)frame_88),*(char **)lift_load(&PTR_CONFIG_FILE_LOADED_00bc5818, 0, 8));
  local_70 = (undefined **)&PTR_LAB_00b9b4a8;
                    /* try { // try from 0086e098 to 0086e0a3 has its CatchHandler @ 0086e120 */
  pGStack_68 = (GLProgramCache *)(self);
  local_50 = &local_70;
  pEVar2 = (EventListener *)
           cocos2d_EventListenerCustom_create((void *)((lift_string *)frame_88),(function *)&local_70);
  if (&local_70 == local_50) {
    pcVar4 = (code *)(*local_50)[4];
  }
  else {
    if (local_50 == (undefined ***)0x0) goto LAB_0086e0d0;
    pcVar4 = (code *)(*local_50)[5];
  }
  lift_fcall((unsigned long)((unsigned long)pcVar4));
LAB_0086e0d0:
  if (((byte)((unsigned char *)frame_88)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_88 + 0x10))));
  }
  lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
  cocos2d_EventDispatcher_addEventListenerWithFixedPriority(*(EventDispatcher **)(lVar3 + 0xb0),pEVar2,-1);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 1;
}

static lift_fn_register lift_reg_cocos2d_GLProgramCache_init_76e048(0x76e048UL, (void *)static_cast<undefined8 (*)(GLProgramCache *)>(&cocos2d_GLProgramCache_init));
