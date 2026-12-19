#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dispatchTouchEvent @ 0x8434e4

/* cocos2d_EventDispatcher_dispatchTouchEvent(cocos2d::EventTouch*) */

void __thiscall
cocos2d_EventDispatcher_dispatchTouchEvent(EventDispatcher *self,EventTouch *param_1)

{
  void *pvVar1;
  void *pvVar2;
  ulong __n;
  long lVar3;
  undefined *puVar4;
  long lVar5;
  EventDispatcher *this_00;
  void *__s;
  size_t __n_00;
  code *pcVar6;
  EventListenerVector *pEVar7;
  EventListenerVector *pEVar8;
  char local_dc [4];
  long local_d8;
  void *local_d0;
  void *local_c8;
  void *local_c0;
  void *local_b8;
  undefined1 local_ac [4];
  EventTouch *local_a8;
  undefined **local_a0;
  EventTouch **ppEStack_98;
  void **local_90;
  EventDispatcher *pEStack_88;
  EventDispatcher *local_80;
  long local_68;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_LISTENER_ID_00bc2b70, 0, 8);
  lVar3 = tpidr_el0;
  local_68 = *(long *)(lVar3 + 0x28);
  local_a8 = (EventTouch *)(param_1);
  cocos2d_EventDispatcher_sortEventListeners(self,(void *)lift_load(&PTR_LISTENER_ID_00bc2b70, 0, 8));
  cocos2d_EventDispatcher_sortEventListeners(self,(void *)lift_load(&PTR_LISTENER_ID_00bc2540, 0, 8));
  lVar5 = std::
          __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x10),(void *)puVar4);
  if (lVar5 == 0) {
    pEVar7 = (EventListenerVector *)0x0;
  }
  else {
    pEVar7 = (EventListenerVector *)(*(EventListenerVector **)(lVar5 + 0x28));
  }
  this_00 = (EventDispatcher *)
            std::
            __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
            ::
            find<lift_string>
                      ((void
                        *)(((unsigned char *)self) + 0x10),(void *)lift_load(&PTR_LISTENER_ID_00bc2540, 0, 8));
  if (this_00 == (EventDispatcher *)0x0) {
    pEVar8 = (EventListenerVector *)0x0;
    if (pEVar7 == (EventListenerVector *)0x0) goto LAB_00843784;
  }
  else {
    pEVar8 = (EventListenerVector *)(*(EventListenerVector **)(((unsigned char *)this_00) + 0x28));
    if (pEVar7 == (EventListenerVector *)0x0 && pEVar8 == (EventListenerVector *)0x0)
    goto LAB_00843784;
  }
  local_ac[0] = pEVar7 != (EventListenerVector *)0x0 && pEVar8 != (EventListenerVector *)0x0;
  pvVar2 = *(void **)(((unsigned char *)param_1) + 0x28);
  local_c0 = (void *)0x0;
  local_b8 = (void *)0x0;
  local_c8 = (void *)0x0;
  __n = *(long *)(((unsigned char *)param_1) + 0x30) - (long)pvVar2;
  if (__n == 0) {
    __s = (void *)0x0;
    pvVar2 = local_d0;
  }
  else {
    if ((ulong)((long)__n >> 3) >> 0x3d != 0) {
                    /* try { // try from 008437b8 to 008437bf has its CatchHandler @ 008437e0 */
                    /* WARNING: Subroutine does not return */
      lift_unreachable();
    }
                    /* try { // try from 008435c4 to 008435cb has its CatchHandler @ 008437e0 */
    __s = (decltype(__s))lift_new(__n);
    __n_00 = ((long)__n >> 3) * 8;
    pvVar1 = (void *)((long)__s + __n_00);
    local_c8 = __s;
    local_b8 = pvVar1;
    memset(__s,0,__n_00);
    local_c0 = pvVar1;
    this_00 = (EventDispatcher *)(memmove(__s,pvVar2,__n));
    pvVar2 = local_d0;
  }
  local_d0 = __s;
  if ((pEVar7 != (EventListenerVector *)0x0) &&
     (local_d8 = *(long *)(((unsigned char *)param_1) + 0x28), pvVar2 = local_d0, *(long *)(((unsigned char *)param_1) + 0x30) != local_d8
     )) {
    do {
      local_dc[0] = '\0';
      local_80 = (EventDispatcher *)0x0;
                    /* try { // try from 00843664 to 0084366b has its CatchHandler @ 008437fc */
      local_80 = (EventDispatcher *)(lift_new(0x40));
      *(undefined ***)local_80 = &PTR_LAB_00b9a6f0;
      *(EventTouch ***)(((unsigned char *)local_80) + 8) = &local_a8;
      *(long **)(((unsigned char *)local_80) + 0x10) = &local_d8;
      *(EventDispatcher **)(((unsigned char *)local_80) + 0x18) = self;
      *(undefined1 **)(((unsigned char *)local_80) + 0x20) = local_ac;
      *(void ***)(((unsigned char *)local_80) + 0x28) = &local_d0;
      *(void ***)(((unsigned char *)local_80) + 0x30) = &local_c8;
      *(char **)(((unsigned char *)local_80) + 0x38) = local_dc;
                    /* try { // try from 00843688 to 00843693 has its CatchHandler @ 0084380c */
      cocos2d_EventDispatcher_dispatchTouchEventToListeners(local_80,pEVar7,(function *)&local_a0);
      if ((EventDispatcher *)&local_a0 == local_80) {
        pcVar6 = (code *)(*(undefined ***)local_80)[4];
LAB_008436b8:
        this_00 = (EventDispatcher *)lift_fcall((unsigned long)((unsigned long)pcVar6));
      }
      else {
        this_00 = (EventDispatcher *)0x0;
        if (local_80 != (EventDispatcher *)0x0) {
          pcVar6 = (code *)(*(undefined ***)local_80)[5];
          goto LAB_008436b8;
        }
      }
      if (((unsigned char *)local_a8)[0x10] != (unsigned char)0x0) goto joined_r0x008436e8;
      if (local_dc[0] == '\0') {
        local_d0 = (void *)((long)local_d0 + 8);
      }
      local_d8 = local_d8 + 8;
    } while (local_d8 != *(long *)(((unsigned char *)param_1) + 0x30));
    param_1 = local_a8;
    pvVar2 = local_d0;
  }
  local_d0 = pvVar2;
  if ((pEVar8 == (EventListenerVector *)0x0) || (local_c0 == local_c8)) {
LAB_00843768:
                    /* try { // try from 00843768 to 00843773 has its CatchHandler @ 008437f8 */
    cocos2d_EventDispatcher_updateListeners(self,(Event *)param_1);
  }
  else {
    ppEStack_98 = &local_a8;
    local_90 = &local_c8;
    local_a0 = (undefined **)&PTR_LAB_00b9a770;
                    /* try { // try from 00843728 to 00843733 has its CatchHandler @ 008437c0 */
    pEStack_88 = (EventDispatcher *)(self);
    local_80 = (EventDispatcher *)&local_a0;
    cocos2d_EventDispatcher_dispatchTouchEventToListeners(this_00,pEVar8,(function *)&local_a0);
    if ((EventDispatcher *)&local_a0 == local_80) {
      pcVar6 = (code *)(*(undefined ***)local_80)[4];
LAB_00843758:
      lift_fcall((unsigned long)((unsigned long)pcVar6));
    }
    else if (local_80 != (EventDispatcher *)0x0) {
      pcVar6 = (code *)(*(undefined ***)local_80)[5];
      goto LAB_00843758;
    }
    param_1 = local_a8;
    if (((unsigned char *)local_a8)[0x10] == (unsigned char)0x0) goto LAB_00843768;
  }
joined_r0x008436e8:
  if (local_c8 != (void *)0x0) {
    local_c0 = local_c8;
    lift_delete(local_c8);
  }
LAB_00843784:
  if (*(long *)(lVar3 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_dispatchTouchEvent(0x7434e4UL, (void *)static_cast<void (*)(EventDispatcher *, EventTouch *)>(&cocos2d_EventDispatcher_dispatchTouchEvent));
