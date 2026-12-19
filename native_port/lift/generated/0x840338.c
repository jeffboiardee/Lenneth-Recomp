#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// EventDispatcher @ 0x840338

/* cocos2d_EventDispatcher_EventDispatcher() */

void __thiscall cocos2d_EventDispatcher_EventDispatcher__0x840338(EventDispatcher *self)

{
  long lVar1;
  ulong uVar2;
  undefined8 uVar3;
  void *pvVar4;
  void **pp_Var5;
  void *p_Var6;
  void
  *this_00;
    alignas(8) unsigned char frame_88[0x18];
  __tree_end_node *p_Stack_70;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  cocos2d_Ref_Ref((Ref *)self);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1738) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x30) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x58) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x80) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xa8) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xd0) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(EventDispatcher **)(((unsigned char *)self) + 0x108) = (EventDispatcher *)(((unsigned char *)self) + 0x110);
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x120) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x124) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  this_00 = (void
             *)(((unsigned char *)self) + 0x130);
  *(EventDispatcher **)this_00 = ((unsigned char *)self) + 0x138;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
                    /* try { // try from 00840414 to 00840433 has its CatchHandler @ 00840684 */
  pvVar4 = (decltype(pvVar4))lift_new(400);
  *(void **)(((unsigned char *)self) + 0xe0) = pvVar4;
  *(void **)(((unsigned char *)self) + 0xd8) = pvVar4;
  *(long *)(((unsigned char *)self) + 0xe8) = (long)pvVar4 + 400;
  pvVar4 = (decltype(pvVar4))lift_new(400);
  *(void **)(((unsigned char *)self) + 0xf8) = pvVar4;
  *(void **)(((unsigned char *)self) + 0xf0) = pvVar4;
  *(long *)(((unsigned char *)self) + 0x100) = (long)pvVar4 + 400;
                    /* try { // try from 00840444 to 00840453 has its CatchHandler @ 00840660 */
  lift_string_lift_string
            ((lift_string *)
             ((ulong *)((char *)frame_88 + 0x0)),"event_come_to_foreground");
                    /* try { // try from 00840454 to 00840463 has its CatchHandler @ 0084066c */
  pp_Var5 = std::
            __tree<lift_string,std::less<lift_string>,std::allocator<lift_string>>
            ::
            __find_equal<lift_string>
                      (this_00,&p_Stack_70,(void *)((ulong *)((char *)frame_88 + 0x0)));
  if (*pp_Var5 == (void *)0x0) {
                    /* try { // try from 00840528 to 00840533 has its CatchHandler @ 0084066c */
    p_Var6 = (void *)(lift_new(0x38));
    pvVar4 = (*((void **)((char *)frame_88 + 0x10)));
    uVar3 = (*((undefined8 *)((char *)frame_88 + 0x8)));
    uVar2 = (*((ulong *)((char *)frame_88 + 0x0)));
    (*((undefined8 *)((char *)frame_88 + 0x8))) = 0;
    (*((void **)((char *)frame_88 + 0x10))) = (void *)0x0;
    (*((ulong *)((char *)frame_88 + 0x0))) = 0;
    *(undefined8 *)p_Var6 = 0;
    *(undefined8 *)((char *)p_Var6 + 8) = 0;
    *(void **)((char *)p_Var6 + 0x30) = pvVar4;
    *(undefined8 *)((char *)p_Var6 + 0x28) = uVar3;
    *(ulong *)((char *)p_Var6 + 0x20) = uVar2;
    *(__tree_end_node **)((char *)p_Var6 + 0x10) = p_Stack_70;
    *pp_Var5 = p_Var6;
    if (**(long **)this_00 != 0) {
      *(long *)this_00 = **(long **)this_00;
      p_Var6 = (void *)(*pp_Var5);
    }
    std::__tree_balance_after_insert<std::__tree_node_base<void*>*>
              (*(void **)(((unsigned char *)self) + 0x138),p_Var6);
    *(long *)(((unsigned char *)self) + 0x140) = *(long *)(((unsigned char *)self) + 0x140) + 1;
  }
  if (((*((ulong *)((char *)frame_88 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_88 + 0x10))));
  }
                    /* try { // try from 00840480 to 0084048f has its CatchHandler @ 0084065c */
  lift_string_lift_string
            ((lift_string *)
             ((ulong *)((char *)frame_88 + 0x0)),"event_come_to_background");
                    /* try { // try from 00840490 to 0084049f has its CatchHandler @ 00840668 */
  pp_Var5 = std::
            __tree<lift_string,std::less<lift_string>,std::allocator<lift_string>>
            ::
            __find_equal<lift_string>
                      (this_00,&p_Stack_70,(void *)((ulong *)((char *)frame_88 + 0x0)));
  if (*pp_Var5 == (void *)0x0) {
                    /* try { // try from 0084058c to 00840597 has its CatchHandler @ 00840668 */
    p_Var6 = (void *)(lift_new(0x38));
    pvVar4 = (*((void **)((char *)frame_88 + 0x10)));
    uVar3 = (*((undefined8 *)((char *)frame_88 + 0x8)));
    uVar2 = (*((ulong *)((char *)frame_88 + 0x0)));
    (*((undefined8 *)((char *)frame_88 + 0x8))) = 0;
    (*((void **)((char *)frame_88 + 0x10))) = (void *)0x0;
    (*((ulong *)((char *)frame_88 + 0x0))) = 0;
    *(undefined8 *)p_Var6 = 0;
    *(undefined8 *)((char *)p_Var6 + 8) = 0;
    *(void **)((char *)p_Var6 + 0x30) = pvVar4;
    *(undefined8 *)((char *)p_Var6 + 0x28) = uVar3;
    *(ulong *)((char *)p_Var6 + 0x20) = uVar2;
    *(__tree_end_node **)((char *)p_Var6 + 0x10) = p_Stack_70;
    *pp_Var5 = p_Var6;
    if (**(long **)this_00 != 0) {
      *(long *)this_00 = **(long **)this_00;
      p_Var6 = (void *)(*pp_Var5);
    }
    std::__tree_balance_after_insert<std::__tree_node_base<void*>*>
              (*(void **)(((unsigned char *)self) + 0x138),p_Var6);
    *(long *)(((unsigned char *)self) + 0x140) = *(long *)(((unsigned char *)self) + 0x140) + 1;
  }
  if (((*((ulong *)((char *)frame_88 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_88 + 0x10))));
  }
                    /* try { // try from 008404bc to 008404cb has its CatchHandler @ 00840658 */
  lift_string_lift_string
            ((lift_string *)
             ((ulong *)((char *)frame_88 + 0x0)),"event_renderer_recreated");
                    /* try { // try from 008404cc to 008404db has its CatchHandler @ 00840664 */
  pp_Var5 = std::
            __tree<lift_string,std::less<lift_string>,std::allocator<lift_string>>
            ::
            __find_equal<lift_string>
                      (this_00,&p_Stack_70,(void *)((ulong *)((char *)frame_88 + 0x0)));
  if (*pp_Var5 == (void *)0x0) {
                    /* try { // try from 008405f0 to 008405fb has its CatchHandler @ 00840664 */
    p_Var6 = (void *)(lift_new(0x38));
    pvVar4 = (*((void **)((char *)frame_88 + 0x10)));
    uVar3 = (*((undefined8 *)((char *)frame_88 + 0x8)));
    uVar2 = (*((ulong *)((char *)frame_88 + 0x0)));
    (*((undefined8 *)((char *)frame_88 + 0x8))) = 0;
    (*((void **)((char *)frame_88 + 0x10))) = (void *)0x0;
    (*((ulong *)((char *)frame_88 + 0x0))) = 0;
    *(undefined8 *)p_Var6 = 0;
    *(undefined8 *)((char *)p_Var6 + 8) = 0;
    *(void **)((char *)p_Var6 + 0x30) = pvVar4;
    *(undefined8 *)((char *)p_Var6 + 0x28) = uVar3;
    *(ulong *)((char *)p_Var6 + 0x20) = uVar2;
    *(__tree_end_node **)((char *)p_Var6 + 0x10) = p_Stack_70;
    *pp_Var5 = p_Var6;
    if (**(long **)this_00 != 0) {
      *(long *)this_00 = **(long **)this_00;
      p_Var6 = (void *)(*pp_Var5);
    }
    std::__tree_balance_after_insert<std::__tree_node_base<void*>*>
              (*(void **)(((unsigned char *)self) + 0x138),p_Var6);
    *(long *)(((unsigned char *)self) + 0x140) = *(long *)(((unsigned char *)self) + 0x140) + 1;
  }
  if (((*((ulong *)((char *)frame_88 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_88 + 0x10))));
  }
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_EventDispatcher(0x740338UL, (void *)static_cast<void (*)(EventDispatcher *)>(&cocos2d_EventDispatcher_EventDispatcher__0x840338));
