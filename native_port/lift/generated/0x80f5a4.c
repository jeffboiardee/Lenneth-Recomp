#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// RenderTexture @ 0x80f5a4

/* cocos2d_RenderTexture_RenderTexture() */

void __thiscall cocos2d_RenderTexture_RenderTexture(RenderTexture *self)

{
  long lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  EventListener *pEVar4;
  code *pcVar5;
    alignas(8) unsigned char frame_b8[0x18];
    alignas(8) unsigned char frame_a0[0x28];
  undefined8 uStack_90;
  undefined **local_80;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  cocos2d_Node_Node((Node *)self);
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc5fe0, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2c0) = 0x0;
  *(undefined **)self = puVar3 + 0x10;
                    /* try { // try from 0080f5f0 to 0080f5fb has its CatchHandler @ 0080f9ac */
  cocos2d_Rect_Rect((Rect *)(((unsigned char *)self) + 0x2c4),(Rect *)lift_load(&PTR_ZERO_00bbff08, 0, 8));
                    /* try { // try from 0080f600 to 0080f60b has its CatchHandler @ 0080f9a4 */
  cocos2d_Rect_Rect((Rect *)(((unsigned char *)self) + 0x2d4),(Rect *)lift_load(&PTR_ZERO_00bbff08, 0, 8));
                    /* try { // try from 0080f610 to 0080f61b has its CatchHandler @ 0080f99c */
  cocos2d_Rect_Rect((Rect *)(((unsigned char *)self) + 0x2e4),(Rect *)lift_load(&PTR_ZERO_00bbff08, 0, 8));
  uVar2 = (decltype(uVar2))lift_load(&DAT_009ddb30, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x2fc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2f4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x308) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x318) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x310) = 0;
  *(undefined8 *)(((unsigned char *)self) + 800) = uVar2;
                    /* try { // try from 0080f640 to 0080f66b has its CatchHandler @ 0080f9b4 */
  cocos2d_Color4F_Color4F((Color4F *)(((unsigned char *)self) + 0x328),0.0,0.0,0.0,0.0);
  *(undefined8 *)(((unsigned char *)self) + 0x348) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x338) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x340) = 0x0;
  cocos2d_GroupCommand_GroupCommand((GroupCommand *)(((unsigned char *)self) + 0x350));
                    /* try { // try from 0080f670 to 0080f67b has its CatchHandler @ 0080f994 */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x370));
                    /* try { // try from 0080f680 to 0080f68b has its CatchHandler @ 0080f98c */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x3c0));
                    /* try { // try from 0080f690 to 0080f69b has its CatchHandler @ 0080f984 */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x410));
                    /* try { // try from 0080f6a0 to 0080f6ab has its CatchHandler @ 0080f97c */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x460));
                    /* try { // try from 0080f6b0 to 0080f6bb has its CatchHandler @ 0080f974 */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x4b0));
                    /* try { // try from 0080f6c4 to 0080f6cb has its CatchHandler @ 0080f96c */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x500));
  *(undefined8 *)(((unsigned char *)self) + 0x570) = 0;
                    /* try { // try from 0080f6d4 to 0080f6db has its CatchHandler @ 0080f964 */
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0x580));
                    /* try { // try from 0080f6e0 to 0080f6e7 has its CatchHandler @ 0080f95c */
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0x5c0));
                    /* try { // try from 0080f6ec to 0080f6f3 has its CatchHandler @ 0080f954 */
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0x600));
                    /* try { // try from 0080f6f8 to 0080f6ff has its CatchHandler @ 0080f94c */
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0x640));
                    /* try { // try from 0080f700 to 0080f70f has its CatchHandler @ 0080f8b4 */
  lift_string_lift_string(((lift_string *)frame_b8),"event_come_to_background");
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc5770, 0, 8);
  (*((undefined **)((char *)frame_a0 + 0x0))) = (*(unsigned char **)&PTR_vtable_00bc5770) + 0x10;
  uStack_90 = 0;
  (*((undefined **)((char *)frame_a0 + 0x8))) = (undefined *)lift_load(&PTR_listenToBackground_00bbfce8, 0, 8);
                    /* try { // try from 0080f73c to 0080f747 has its CatchHandler @ 0080f880 */
  (*((RenderTexture **)((char *)frame_a0 + 0x18))) = self;
  local_80 = ((undefined **)((char *)frame_a0 + 0x0));
  pEVar4 = (EventListener *)
           cocos2d_EventListenerCustom_create((void *)((lift_string *)frame_b8),(function *)((undefined **)((char *)frame_a0 + 0x0)));
  if (((undefined **)((char *)frame_a0 + 0x0)) == local_80) {
    pcVar5 = (code *)(*(void **)(*local_80 + 0x20));
LAB_0080f770:
    lift_fcall((unsigned long)((unsigned long)pcVar5));
  }
  else if (local_80 != (undefined **)0x0) {
    pcVar5 = (code *)(*(void **)(*local_80 + 0x28));
    goto LAB_0080f770;
  }
  if (((byte)((unsigned char *)frame_b8)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_b8 + 0x10))));
  }
                    /* try { // try from 0080f788 to 0080f793 has its CatchHandler @ 0080f87c */
  cocos2d_EventDispatcher_addEventListenerWithSceneGraphPriority(*(EventDispatcher **)(((unsigned char *)self) + 0x1d8),pEVar4,(Node *)self);
                    /* try { // try from 0080f794 to 0080f7a3 has its CatchHandler @ 0080f878 */
  lift_string_lift_string(((lift_string *)frame_b8),"event_come_to_foreground");
  (*((undefined **)((char *)frame_a0 + 0x0))) = puVar3 + 0x10;
  uStack_90 = 0;
  (*((undefined **)((char *)frame_a0 + 0x8))) = (undefined *)lift_load(&PTR_listenToForeground_00bc3688, 0, 8);
                    /* try { // try from 0080f7c8 to 0080f7d3 has its CatchHandler @ 0080f858 */
  (*((RenderTexture **)((char *)frame_a0 + 0x18))) = self;
  local_80 = ((undefined **)((char *)frame_a0 + 0x0));
  pEVar4 = (EventListener *)
           cocos2d_EventListenerCustom_create((void *)((lift_string *)frame_b8),(function *)((undefined **)((char *)frame_a0 + 0x0)));
  if (((undefined **)((char *)frame_a0 + 0x0)) == local_80) {
    pcVar5 = (code *)(*(void **)(*local_80 + 0x20));
  }
  else {
    if (local_80 == (undefined **)0x0) goto LAB_0080f800;
    pcVar5 = (code *)(*(void **)(*local_80 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar5));
LAB_0080f800:
  if (((byte)((unsigned char *)frame_b8)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_b8 + 0x10))));
  }
                    /* try { // try from 0080f814 to 0080f81f has its CatchHandler @ 0080f854 */
  cocos2d_EventDispatcher_addEventListenerWithSceneGraphPriority(*(EventDispatcher **)(((unsigned char *)self) + 0x1d8),pEVar4,(Node *)self);
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderTexture_RenderTexture(0x70f5a4UL, (void *)static_cast<void (*)(RenderTexture *)>(&cocos2d_RenderTexture_RenderTexture));
