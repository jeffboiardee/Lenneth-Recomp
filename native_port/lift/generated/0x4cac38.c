#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateTopTime @ 0x4cac38
/* NOTE: hand-fixed: FUN_004cbae4 is a __vsnprintf_chk wrapper (snprintf); the StInfoSSAE receiver is a pointer, not int. */

/* FrameWallNode_updateTopTime() */

void __thiscall FrameWallNode_updateTopTime(FrameWallNode *self)

{
  ulong uVar1;
  void *pvVar2;
  int iVar3;
  long lVar4;
  char *pcVar5;
  tm *ptVar6;
  undefined8 uVar7;
    alignas(8) unsigned char frame_90[0x18];
    alignas(8) unsigned char frame_78[0x18];
  time_t local_60;
  char acStack_58 [16];
  long local_48;
  
  lVar4 = tpidr_el0;
  local_48 = *(long *)(lVar4 + 0x28);
  if ((((unsigned char *)self)[0x322] != (unsigned char)0x0) && (*(long *)(((unsigned char *)self) + 0x328) != 0)) {
    local_60 = time((time_t *)0x0);
    ptVar6 = (tm *)(localtime(&local_60));
    uVar7 = *(undefined8 *)(((unsigned char *)self) + 0x328);
    snprintf(acStack_58,0x10,"%d",ptVar6->tm_hour);
    lift_string_lift_string(((lift_string *)frame_78),acStack_58);
    pvVar2 = (void *)((ulong)((lift_string *)frame_78) | 1);
    if (((byte)((unsigned char *)frame_78)[0] & 1) != 0) {
      pvVar2 = (*((void **)((char *)frame_78 + 0x10)));
    }
                    /* try { // try from 004cacc8 to 004cacd3 has its CatchHandler @ 004cae4c */
    CSprSSBP_StInfoSSAE_SetString((long)uVar7,(char *)0x0,pvVar2);
    if (((byte)((unsigned char *)frame_78)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_78 + 0x10))));
    }
    iVar3 = ptVar6->tm_min;
    lift_string_lift_string(((lift_string *)frame_78),"");
    if (iVar3 < 10) {
                    /* try { // try from 004cad00 to 004cad13 has its CatchHandler @ 004cae5c */
      lift_string_append(((lift_string *)frame_78),"0",1);
                    /* try { // try from 004cad14 to 004cad3b has its CatchHandler @ 004cae44 */
      snprintf(acStack_58,0x10,"%d",iVar3);
      lift_string_lift_string(((lift_string *)frame_90),acStack_58);
      uVar1 = (ulong)((byte)((unsigned char *)frame_90)[0] >> 1);
      pcVar5 = (char *)((ulong)((lift_string *)frame_90) | 1);
      if (((byte)((unsigned char *)frame_90)[0] & 1) != 0) {
        uVar1 = (*((ulong *)((char *)frame_90 + 0x8)));
        pcVar5 = (*((char **)((char *)frame_90 + 0x10)));
      }
                    /* try { // try from 004cad58 to 004cad5f has its CatchHandler @ 004cae24 */
      lift_string_append(((lift_string *)frame_78),pcVar5,uVar1);
    }
    else {
                    /* try { // try from 004cad64 to 004cad8b has its CatchHandler @ 004cae48 */
      snprintf(acStack_58,0x10,"%d",iVar3);
      lift_string_lift_string(((lift_string *)frame_90),acStack_58);
      uVar1 = (ulong)((byte)((unsigned char *)frame_90)[0] >> 1);
      pcVar5 = (char *)((ulong)((lift_string *)frame_90) | 1);
      if (((byte)((unsigned char *)frame_90)[0] & 1) != 0) {
        uVar1 = (*((ulong *)((char *)frame_90 + 0x8)));
        pcVar5 = (*((char **)((char *)frame_90 + 0x10)));
      }
                    /* try { // try from 004cada8 to 004cadaf has its CatchHandler @ 004cae20 */
      lift_string_append(((lift_string *)frame_78),pcVar5,uVar1);
    }
    if (((byte)((unsigned char *)frame_90)[0] & 1) != 0) {
      lift_delete((*((char **)((char *)frame_90 + 0x10))));
    }
    pvVar2 = (void *)((ulong)((lift_string *)frame_78) | 1);
    if (((byte)((unsigned char *)frame_78)[0] & 1) != 0) {
      pvVar2 = (*((void **)((char *)frame_78 + 0x10)));
    }
                    /* try { // try from 004caddc to 004cade3 has its CatchHandler @ 004cae5c */
    CSprSSBP_StInfoSSAE_SetString((long)*(undefined8 *)(((unsigned char *)self) + 0x328),(char *)0x1,pvVar2);
    if (((byte)((unsigned char *)frame_78)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_78 + 0x10))));
    }
  }
  if (*(long *)(lVar4 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FrameWallNode_updateTopTime(0x3cac38UL, (void *)static_cast<void (*)(FrameWallNode *)>(&FrameWallNode_updateTopTime));
