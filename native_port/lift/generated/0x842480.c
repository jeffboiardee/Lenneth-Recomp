#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// forceAddEventListener @ 0x842480

/* cocos2d_EventDispatcher_forceAddEventListener(cocos2d::EventListener*) */

void __thiscall
cocos2d_EventDispatcher_forceAddEventListener__0x842480(EventDispatcher *self,EventListener *param_1)

{
  long lVar1;
  void *__src;
  long lVar2;
  ulong uVar3;
  Node *pNVar4;
  EventListenerVector *this_00;
  void *__dest;
    alignas(8) unsigned char frame_a0[0x20];
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  lift_string_basic_string(((lift_string *)((char *)frame_80 + 0x0)),(void *)(((unsigned char *)param_1) + 0x48));
                    /* try { // try from 008424c4 to 008424cf has its CatchHandler @ 0084269c */
  lVar2 = std::
          __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x10),(void *)((lift_string *)((char *)frame_80 + 0x0)));
  if (lVar2 != 0) {
    this_00 = (EventListenerVector *)(*(EventListenerVector **)(lVar2 + 0x28));
    goto LAB_008425a8;
  }
  this_00 = (EventListenerVector *)(lift_new(0x18));
  __src = (*((void **)((char *)frame_80 + 0x10)));
  if (this_00 != (EventListenerVector *)0x0) {
    *(undefined8 *)this_00 = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 8) = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 0x10) = 0;
  }
  (*((ulong *)((char *)frame_a0 + 0x8))) = 0;
  (*((void **)((char *)frame_a0 + 0x10))) = (void *)0x0;
  (*((ulong *)((char *)frame_a0 + 0x0))) = 0;
  if (((byte)((unsigned char *)frame_80)[0x0] & 1) == 0) {
    (*((ulong *)((char *)frame_a0 + 0x0))) = lift_load(((lift_string *)((char *)frame_80 + 0x0)), 0, 8);
    (*((ulong *)((char *)frame_a0 + 0x8))) = (*((ulong *)((char *)frame_80 + 0x8)));
    (*((void **)((char *)frame_a0 + 0x10))) = (*((void **)((char *)frame_80 + 0x10)));
  }
  else {
    if (0xffffffffffffffef < (*((ulong *)((char *)frame_80 + 0x8)))) {
                    /* try { // try from 0084265c to 00842663 has its CatchHandler @ 00842664 */
                    /* WARNING: Subroutine does not return */
      lift_unreachable();
    }
    if ((*((ulong *)((char *)frame_80 + 0x8))) < 0x17) {
      __dest = (void *)((ulong)((ulong *)((char *)frame_a0 + 0x0)) | 1);
      (*((ulong *)((char *)frame_a0 + 0x0))) = (ulong)(byte)((int)(*((ulong *)((char *)frame_80 + 0x8))) << 1);
      if ((*((ulong *)((char *)frame_80 + 0x8))) != 0) goto LAB_00842570;
    }
    else {
      uVar3 = (*((ulong *)((char *)frame_80 + 0x8))) + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 00842558 to 0084255f has its CatchHandler @ 00842664 */
      __dest = (decltype(__dest))lift_new(uVar3);
      (*((ulong *)((char *)frame_a0 + 0x0))) = uVar3 | 1;
      (*((ulong *)((char *)frame_a0 + 0x8))) = (*((ulong *)((char *)frame_80 + 0x8)));
      (*((void **)((char *)frame_a0 + 0x10))) = __dest;
LAB_00842570:
      memcpy(__dest,__src,(*((ulong *)((char *)frame_80 + 0x8))));
    }
    *(undefined1 *)((long)__dest + (*((ulong *)((char *)frame_80 + 0x8)))) = 0;
  }
  (*((EventListenerVector **)((char *)frame_a0 + 0x18))) = this_00;
                    /* try { // try from 00842588 to 00842597 has its CatchHandler @ 00842668 */
  std::
  __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
  ::
  __emplace_unique_key_args<lift_string,std::pair<lift_string,EventListenerVector*>>
            ((void
              *)(((unsigned char *)self) + 0x10),(void *)((ulong *)((char *)frame_a0 + 0x0)),(pair_conflict *)((ulong *)((char *)frame_a0 + 0x0)));
  if (((*((ulong *)((char *)frame_a0 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_a0 + 0x10))));
  }
LAB_008425a8:
                    /* try { // try from 008425a8 to 008425df has its CatchHandler @ 0084269c */
  EventListenerVector_push_back(this_00,param_1);
  if (*(int *)(((unsigned char *)param_1) + 100) == 0) {
    cocos2d_EventDispatcher_setDirty(self,((lift_string *)((char *)frame_80 + 0x0)),2);
    pNVar4 = (Node *)(*(Node **)(((unsigned char *)param_1) + 0x68));
                    /* try { // try from 008425e4 to 00842617 has its CatchHandler @ 00842698 */
    cocos2d_EventDispatcher_associateNodeAndEventListener(self,pNVar4,param_1);
    uVar3 = lift_icall((void *)(*(long *)((unsigned char *)pNVar4) + 0x308), pNVar4);
    if ((uVar3 & 1) != 0) {
      cocos2d_EventDispatcher_resumeEventListenersForTarget(self,pNVar4,false);
    }
  }
  else {
    cocos2d_EventDispatcher_setDirty(self,((lift_string *)((char *)frame_80 + 0x0)),1);
  }
  if (((byte)((unsigned char *)frame_80)[0x0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_80 + 0x10))));
  }
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_forceAddEventListener(0x742480UL, (void *)static_cast<void (*)(EventDispatcher *, EventListener *)>(&cocos2d_EventDispatcher_forceAddEventListener__0x842480));
