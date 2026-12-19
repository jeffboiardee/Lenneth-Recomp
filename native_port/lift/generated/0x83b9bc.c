#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x83b9bc

/* cocos2d_Director_init() */

undefined8 __thiscall cocos2d_Director_init(Director *self)

{
  long lVar1;
  void *pvVar2;
  undefined8 uVar3;
  Scheduler *this_00;
  ActionManager *this_01;
  EventDispatcher *this_02;
  EventCustom *pEVar4;
  TextureCache *this_03;
  Renderer *this_04;
  code *pcVar5;
  void *pvVar6;
  long lVar7;
    alignas(8) unsigned char frame_90[0x28];
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  cocos2d_Director_setDefaultValues(self);
  pvVar6 = *(void **)(((unsigned char *)self) + 0x158);
  *(undefined8 *)(((unsigned char *)self) + 400) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  if ((ulong)(*(long *)(((unsigned char *)self) + 0x168) - (long)pvVar6 >> 3) < 0xf) {
    lVar7 = *(long *)(((unsigned char *)self) + 0x160) - (long)pvVar6;
    pvVar2 = (decltype(pvVar2))lift_new(0x78);
    if (0 < lVar7) {
      __memcpy_chk(pvVar2,pvVar6,lVar7,0x78);
      pvVar6 = *(void **)(((unsigned char *)self) + 0x158);
    }
    *(void **)(((unsigned char *)self) + 0x158) = pvVar2;
    *(long *)(((unsigned char *)self) + 0x160) = (long)pvVar2 + lVar7;
    *(long *)(((unsigned char *)self) + 0x168) = (long)pvVar2 + 0x78;
    if (pvVar6 != (void *)0x0) {
      lift_delete(pvVar6);
    }
  }
  *(undefined4 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x10c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x134) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  uVar3 = std::chrono::steady_clock::now().time_since_epoch().count();
  *(undefined8 *)(((unsigned char *)self) + 0x170) = uVar3;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x130) = 0x0;
  *(undefined2 *)(((unsigned char *)self) + 0xc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x138) = 0x3f800000;
  lift_assign_blob((Size *)(((unsigned char *)self) + 0x180),(Size *)lift_load(&PTR_ZERO_00bc2620, 0, 8));
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x188) = 0x3f800000;
  this_00 = (Scheduler *)(lift_new(0x88));
  if (this_00 != (Scheduler *)0x0) {
                    /* try { // try from 0083babc to 0083bac3 has its CatchHandler @ 0083be18 */
    cocos2d_Scheduler_Scheduler(this_00);
  }
  *(Scheduler **)(((unsigned char *)self) + 0xa0) = this_00;
  this_01 = (ActionManager *)(lift_new(0x28));
  if (this_01 == (ActionManager *)0x0) {
    (*((ActionManager **)((char *)frame_90 + 0x8))) = (ActionManager *)0x0;
  }
  else {
                    /* try { // try from 0083bae0 to 0083bae7 has its CatchHandler @ 0083be04 */
    cocos2d_ActionManager_ActionManager(this_01);
    this_00 = (Scheduler *)(*(Scheduler **)(((unsigned char *)self) + 0xa0));
    (*((ActionManager **)((char *)frame_90 + 0x8))) = this_01;
  }
  *(ActionManager **)(((unsigned char *)self) + 0xa8) = this_01;
  (*((undefined **)((char *)frame_90 + 0x0))) = (*(unsigned char **)&PTR_vtable_00bc5e50) + 0x10;
  (*((long **)((char *)frame_90 + 0x20))) = (long *)((undefined **)((char *)frame_90 + 0x0));
                    /* try { // try from 0083bb20 to 0083bb33 has its CatchHandler @ 0083be70 */
  cocos2d_Scheduler_schedulePerFrame(this_00,(function *)((undefined **)((char *)frame_90 + 0x0)),this_01,*(int *)lift_load(&PTR_PRIORITY_SYSTEM_00bc1370, 0, 8),false);
  if (((undefined **)((char *)frame_90 + 0x0)) == (undefined **)(*((long **)((char *)frame_90 + 0x20)))) {
    pcVar5 = (code *)(*(void **)(**((long **)((char *)frame_90 + 0x20)) + 0x20));
  }
  else {
    if ((*((long **)((char *)frame_90 + 0x20))) == (long *)0x0) goto LAB_0083bb5c;
    pcVar5 = (code *)(*(void **)(**((long **)((char *)frame_90 + 0x20)) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar5));
LAB_0083bb5c:
  this_02 = (EventDispatcher *)(lift_new(0x148));
  if (this_02 != (EventDispatcher *)0x0) {
                    /* try { // try from 0083bb74 to 0083bb7b has its CatchHandler @ 0083be00 */
    cocos2d_EventDispatcher_EventDispatcher(this_02);
  }
  *(EventDispatcher **)(((unsigned char *)self) + 0xb0) = this_02;
  pEVar4 = (EventCustom *)(lift_new(0x40));
                    /* try { // try from 0083bba0 to 0083bba7 has its CatchHandler @ 0083be54 */
  lift_string_lift_string
            ((lift_string *)
             ((undefined **)((char *)frame_90 + 0x0)),*(char **)lift_load(&PTR_EVENT_AFTER_DRAW_00bc41c8, 0, 8));
                    /* try { // try from 0083bba8 to 0083bbb3 has its CatchHandler @ 0083be3c */
  cocos2d_EventCustom_EventCustom(pEVar4,(void *)((undefined **)((char *)frame_90 + 0x0)));
  *(EventCustom **)(((unsigned char *)self) + 0xc0) = pEVar4;
  if (((ulong)(*((undefined **)((char *)frame_90 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_90 + 0x10))));
    pEVar4 = (EventCustom *)(*(EventCustom **)(((unsigned char *)self) + 0xc0));
  }
  *(Director **)(((unsigned char *)pEVar4) + 0x20) = self;
  pEVar4 = (EventCustom *)(lift_new(0x40));
                    /* try { // try from 0083bbf0 to 0083bbf7 has its CatchHandler @ 0083be38 */
  lift_string_lift_string
            ((lift_string *)
             ((undefined **)((char *)frame_90 + 0x0)),*(char **)lift_load(&PTR_EVENT_AFTER_VISIT_00bc1bc8, 0, 8));
                    /* try { // try from 0083bbf8 to 0083bc03 has its CatchHandler @ 0083be34 */
  cocos2d_EventCustom_EventCustom(pEVar4,(void *)((undefined **)((char *)frame_90 + 0x0)));
  *(EventCustom **)(((unsigned char *)self) + 200) = pEVar4;
  if (((ulong)(*((undefined **)((char *)frame_90 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_90 + 0x10))));
    pEVar4 = (EventCustom *)(*(EventCustom **)(((unsigned char *)self) + 200));
  }
  *(Director **)(((unsigned char *)pEVar4) + 0x20) = self;
  pEVar4 = (EventCustom *)(lift_new(0x40));
                    /* try { // try from 0083bc40 to 0083bc47 has its CatchHandler @ 0083be30 */
  lift_string_lift_string
            ((lift_string *)
             ((undefined **)((char *)frame_90 + 0x0)),*(char **)lift_load(&PTR_EVENT_BEFORE_UPDATE_00bc0198, 0, 8));
                    /* try { // try from 0083bc48 to 0083bc53 has its CatchHandler @ 0083be2c */
  cocos2d_EventCustom_EventCustom(pEVar4,(void *)((undefined **)((char *)frame_90 + 0x0)));
  *(EventCustom **)(((unsigned char *)self) + 0xd0) = pEVar4;
  if (((ulong)(*((undefined **)((char *)frame_90 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_90 + 0x10))));
    pEVar4 = (EventCustom *)(*(EventCustom **)(((unsigned char *)self) + 0xd0));
  }
  *(Director **)(((unsigned char *)pEVar4) + 0x20) = self;
  pEVar4 = (EventCustom *)(lift_new(0x40));
                    /* try { // try from 0083bc90 to 0083bc97 has its CatchHandler @ 0083be28 */
  lift_string_lift_string
            ((lift_string *)
             ((undefined **)((char *)frame_90 + 0x0)),*(char **)lift_load(&PTR_EVENT_AFTER_UPDATE_00bbffe0, 0, 8));
                    /* try { // try from 0083bc98 to 0083bca3 has its CatchHandler @ 0083be24 */
  cocos2d_EventCustom_EventCustom(pEVar4,(void *)((undefined **)((char *)frame_90 + 0x0)));
  *(EventCustom **)(((unsigned char *)self) + 0xd8) = pEVar4;
  if (((ulong)(*((undefined **)((char *)frame_90 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_90 + 0x10))));
    pEVar4 = (EventCustom *)(*(EventCustom **)(((unsigned char *)self) + 0xd8));
  }
  *(Director **)(((unsigned char *)pEVar4) + 0x20) = self;
  pEVar4 = (EventCustom *)(lift_new(0x40));
                    /* try { // try from 0083bce0 to 0083bce7 has its CatchHandler @ 0083be20 */
  lift_string_lift_string
            ((lift_string *)
             ((undefined **)((char *)frame_90 + 0x0)),*(char **)lift_load(&PTR_EVENT_PROJECTION_CHANGED_00bc2a70, 0, 8));
                    /* try { // try from 0083bce8 to 0083bcf3 has its CatchHandler @ 0083be1c */
  cocos2d_EventCustom_EventCustom(pEVar4,(void *)((undefined **)((char *)frame_90 + 0x0)));
  *(EventCustom **)(((unsigned char *)self) + 0xb8) = pEVar4;
  if (((ulong)(*((undefined **)((char *)frame_90 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_90 + 0x10))));
    pEVar4 = (EventCustom *)(*(EventCustom **)(((unsigned char *)self) + 0xb8));
  }
  *(Director **)(((unsigned char *)pEVar4) + 0x20) = self;
  pEVar4 = (EventCustom *)(lift_new(0x40));
  if (pEVar4 == (EventCustom *)0x0) {
    *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  }
  else {
                    /* try { // try from 0083bd34 to 0083bd3b has its CatchHandler @ 0083bdfc */
    lift_string_lift_string
              ((lift_string *)
               ((undefined **)((char *)frame_90 + 0x0)),*(char **)lift_load(&PTR_EVENT_RESET_00bc5e68, 0, 8));
                    /* try { // try from 0083bd3c to 0083bd47 has its CatchHandler @ 0083bdf8 */
    cocos2d_EventCustom_EventCustom(pEVar4,(void *)((undefined **)((char *)frame_90 + 0x0)));
    *(EventCustom **)(((unsigned char *)self) + 0xe0) = pEVar4;
    if (((ulong)(*((undefined **)((char *)frame_90 + 0x0))) & 1) != 0) {
      lift_delete((*((void **)((char *)frame_90 + 0x10))));
    }
  }
  this_03 = (TextureCache *)(lift_new(0x158));
  if (this_03 != (TextureCache *)0x0) {
                    /* try { // try from 0083bd7c to 0083bd83 has its CatchHandler @ 0083bdf4 */
    cocos2d_TextureCache_TextureCache(this_03);
  }
  *(TextureCache **)(((unsigned char *)self) + 0xf8) = this_03;
  cocos2d_Director_initMatrixStack(self);
  this_04 = (Renderer *)(lift_new(0x1b00c8));
  if (this_04 != (Renderer *)0x0) {
                    /* try { // try from 0083bdac to 0083bdb3 has its CatchHandler @ 0083bdf0 */
    cocos2d_Renderer_Renderer(this_04);
  }
  *(Renderer **)(((unsigned char *)self) + 0x198) = this_04;
  cocos2d_RenderState_initialize();
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 1;
}


static lift_fn_register lift_reg_cocos2d_Director_init(0x73b9bcUL, (void *)static_cast<undefined8 (*)(Director *)>(&cocos2d_Director_init));
