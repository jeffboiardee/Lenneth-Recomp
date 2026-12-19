#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00843848(lift_string
                  *param_1,long param_2) LIFT_C_LABEL("FUN_00843848");
// dispatchEvent @ 0x843154

/* lift_c_cocos2d_EventDispatcher_dispatchEvent(cocos2d::Event*) */

void __thiscall cocos2d_EventDispatcher_dispatchEvent(EventDispatcher *self,Event *param_1) LIFT_C_LABEL("cocos2d_EventDispatcher_dispatchEvent");
/* lift_c_cocos2d_EventDispatcher_dispatchEvent(cocos2d::Event*) */

void __thiscall cocos2d_EventDispatcher_dispatchEvent(EventDispatcher *self,Event *param_1)

{
  int iVar1;
  long lVar2;
  long lVar3;
  code *pcVar4;
  alignas(8) unsigned char local_90[0x10];
  void *local_80;
  Event *local_78;
  undefined **local_70;
  Event **ppEStack_68;
  undefined ***local_50;
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  local_78 = (Event *)(param_1);
  if (((byte *)self)[0x124] == (byte)0x0) goto LAB_00843270;
  cocos2d_EventDispatcher_updateDirtyFlagForSceneGraph(self);
  *(int *)(((unsigned char *)self) + 0x120) = *(int *)(((unsigned char *)self) + 0x120) + 1;
  if (*(int *)(((unsigned char *)param_1) + 0xc) == 0) {
                    /* try { // try from 00843228 to 00843233 has its CatchHandler @ 00843298 */
    cocos2d_EventDispatcher_dispatchTouchEvent(self,(EventTouch *)param_1);
  }
  else {
                    /* try { // try from 008431a0 to 008431ab has its CatchHandler @ 008432e0 */
    FUN_00843848((lift_string
                  *)((void *)local_90), (long)(param_1));
                    /* try { // try from 008431ac to 008431b7 has its CatchHandler @ 008432dc */
    cocos2d_EventDispatcher_sortEventListeners(self,(void *)local_90);
    iVar1 = *(int *)(((unsigned char *)param_1) + 0xc);
                    /* try { // try from 008431c0 to 008431c7 has its CatchHandler @ 008432e8 */
    lVar3 = std::
            __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
            ::
            find<lift_string>
                      ((void
                        *)(((unsigned char *)self) + 0x10),(void *)local_90);
    if (lVar3 != 0) {
      ppEStack_68 = &local_78;
      pcVar4 = (code *)lift_load(&PTR_dispatchTouchEventToListeners_00bc2a88, 0, 8);
      if (iVar1 != 3) {
        pcVar4 = (code *)lift_load(&PTR_dispatchEventToListeners_00bc2078, 0, 8);
      }
      local_70 = (undefined **)&PTR_LAB_00b9a660;
                    /* try { // try from 00843200 to 0084320b has its CatchHandler @ 008432a0 */
      local_50 = &local_70;
      lift_fcall((unsigned long)((unsigned long)pcVar4), self,*(undefined8 *)(lVar3 + 0x28),&local_70);
      if (&local_70 == local_50) {
        pcVar4 = (code *)(*local_50)[4];
LAB_00843240:
        lift_fcall((unsigned long)((unsigned long)pcVar4));
      }
      else if (local_50 != (undefined ***)0x0) {
        pcVar4 = (code *)(*local_50)[5];
        goto LAB_00843240;
      }
      param_1 = local_78;
    }
                    /* try { // try from 00843248 to 00843253 has its CatchHandler @ 008432e8 */
    cocos2d_EventDispatcher_updateListeners(self,param_1);
    if (((byte)(uintptr_t)local_90[0] & 1) != 0) {
      lift_delete(local_80);
    }
  }
  *(int *)(((unsigned char *)self) + 0x120) = *(int *)(((unsigned char *)self) + 0x120) + -1;
LAB_00843270:
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_EventDispatcher_dispatchEvent_743154(0x743154UL, (void *)static_cast<void (*)(EventDispatcher *, Event *)>(&cocos2d_EventDispatcher_dispatchEvent));
