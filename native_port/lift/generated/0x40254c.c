#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_003f6d78(long *param_1,long *param_2) LIFT_C_LABEL("FUN_003f6d78");
extern "C" void FUN_003f6fa4(long *param_1,long *param_2) LIFT_C_LABEL("FUN_003f6fa4");
extern "C" void FUN_003f71d0(long *param_1,long *param_2) LIFT_C_LABEL("FUN_003f71d0");
// initMultiTouch @ 0x40254c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* fine_lib_Lib_MultiInput_initMultiTouch(cocos2d::Node*) */

void __thiscall fine_lib_Lib_MultiInput_initMultiTouch(Lib_MultiInput *self,Node *param_1)

{
  long lVar1;
  undefined *puVar2;
  long lVar3;
  EventListener *pEVar4;
  code *pcVar5;
  undefined *local_80;
  undefined *local_78;
  undefined8 uStack_70;
  Lib_MultiInput *local_68;
  long *local_60;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  *(Node **)(((unsigned char *)self) + 8) = param_1;
  if (*(long *)(((unsigned char *)self) + 0x10) != 0) {
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    cocos2d_EventDispatcher_removeEventListener(*(EventDispatcher **)(lVar3 + 0xb0),*(EventListener **)(((unsigned char *)self) + 0x10));
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  }
  lVar3 = (decltype(lVar3))cocos2d_EventListenerTouchOneByOne_create();
  *(long *)(((unsigned char *)self) + 0x10) = lVar3;
  local_80 = (*(unsigned char **)&PTR_vtable_00bc2280) + 0x10;
  uStack_70 = (decltype(uStack_70))lift_load(&_UNK_009c7228, 0, 8);
  local_78 = (undefined *)_DAT_009c7220;
  local_68 = (Lib_MultiInput *)(self);
  local_60 = (long *)&local_80;
  FUN_003f6d78((long *)(&local_80), (long *)(lVar3 + 0x80));
  if (&local_80 == (undefined **)local_60) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x20));
LAB_004025f4:
    lift_fcall((unsigned long)((unsigned long)pcVar5));
  }
  else if (local_60 != (long *)0x0) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x28));
    goto LAB_004025f4;
  }
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc4b38, 0, 8);
  local_80 = (*(unsigned char **)&PTR_vtable_00bc4b38) + 0x10;
  uStack_70 = (decltype(uStack_70))lift_load(&_UNK_009c83c8, 0, 8);
  local_78 = (undefined *)_DAT_009c83c0;
  local_68 = (Lib_MultiInput *)(self);
  local_60 = (long *)&local_80;
  FUN_003f6fa4((long *)(&local_80), (long *)(*(long *)(((unsigned char *)self) + 0x10) + 0xb0));
  if (&local_80 == (undefined **)local_60) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x20));
LAB_00402650:
    lift_fcall((unsigned long)((unsigned long)pcVar5));
  }
  else if (local_60 != (long *)0x0) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x28));
    goto LAB_00402650;
  }
  local_80 = (undefined *)(puVar2 + 0x10);
  uStack_70 = (decltype(uStack_70))lift_load(&_UNK_009c8388, 0, 8);
  local_78 = (undefined *)_DAT_009c8380;
  local_68 = (Lib_MultiInput *)(self);
  local_60 = (long *)&local_80;
  FUN_003f6fa4((long *)(&local_80), (long *)(*(long *)(((unsigned char *)self) + 0x10) + 0xe0));
  if (&local_80 == (undefined **)local_60) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x20));
LAB_004026a4:
    lift_fcall((unsigned long)((unsigned long)pcVar5));
  }
  else if (local_60 != (long *)0x0) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x28));
    goto LAB_004026a4;
  }
  local_80 = (undefined *)(puVar2 + 0x10);
  uStack_70 = (decltype(uStack_70))lift_load(&_UNK_009c8398, 0, 8);
  local_78 = (undefined *)_DAT_009c8390;
  local_68 = (Lib_MultiInput *)(self);
  local_60 = (long *)&local_80;
  FUN_003f6fa4((long *)(&local_80), (long *)(*(long *)(((unsigned char *)self) + 0x10) + 0x110));
  if (&local_80 == (undefined **)local_60) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x20));
LAB_004026f8:
    lift_fcall((unsigned long)((unsigned long)pcVar5));
  }
  else if (local_60 != (long *)0x0) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x28));
    goto LAB_004026f8;
  }
  lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
  cocos2d_EventDispatcher_addEventListenerWithSceneGraphPriority(*(EventDispatcher **)(lVar3 + 0xb0),*(EventListener **)(((unsigned char *)self) + 0x10),param_1);
  pEVar4 = (EventListener *)cocos2d_EventListenerKeyboard_create();
  local_80 = (*(unsigned char **)&PTR_vtable_00bc4b00) + 0x10;
  uStack_70 = 0;
  local_78 = (decltype(local_78))lift_load(&PTR_onKeyReleased_00bc40f0, 0, 8);
  local_68 = (Lib_MultiInput *)(self);
  local_60 = (long *)&local_80;
  FUN_003f71d0((long *)(&local_80), (long *)(((unsigned char *)pEVar4) + 0xb0));
  if (&local_80 == (undefined **)local_60) {
    pcVar5 = (code *)(*(void **)(*local_60 + 0x20));
  }
  else {
    if (local_60 == (long *)0x0) goto LAB_00402778;
    pcVar5 = (code *)(*(void **)(*local_60 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar5));
LAB_00402778:
  lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
  cocos2d_EventDispatcher_addEventListenerWithSceneGraphPriority(*(EventDispatcher **)(lVar3 + 0xb0),pEVar4,param_1);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_initMultiTouch(0x30254cUL, (void *)static_cast<void (*)(Lib_MultiInput *, Node *)>(&fine_lib_Lib_MultiInput_initMultiTouch));
