#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// GLProgramState @ 0x873010

/* cocos2d_GLProgramState_GLProgramState() */

void __thiscall cocos2d_GLProgramState_GLProgramState(GLProgramState *self)

{
  undefined *puVar1;
  long lVar2;
  undefined8 uVar3;
  long lVar4;
  code *pcVar5;
    alignas(8) unsigned char frame_a8[0x18];
  // One std::function object. local_70 is its __f_ pointer at +0x20, so the three share a buffer: as separate
  // locals their distance is up to the compiler.
  alignas(16) unsigned long functor[6] = {};
  undefined **&local_90 = *reinterpret_cast<undefined ***>(&functor[0]);
  GLProgramState *&pGStack_88 = *reinterpret_cast<GLProgramState **>(&functor[1]);
  undefined ***&local_70 = *reinterpret_cast<undefined ****>(&functor[4]);
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc2728) + 0x10;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xc) = 0x1;
  *(undefined **)self = puVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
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
  *(undefined4 *)(((unsigned char *)self) + 0xb0) = 4;
  *(undefined8 *)(((unsigned char *)self) + 0xbc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xcc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xdc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd4) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe4) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe8) = 0x3f800000;
                    /* try { // try from 008730b8 to 008730c7 has its CatchHandler @ 008731b8 */
  lift_string_lift_string(((lift_string *)frame_a8),"event_renderer_recreated");
  local_90 = (undefined **)&PTR_LAB_00b9b598;
                    /* try { // try from 008730dc to 008730e7 has its CatchHandler @ 00873168 */
  pGStack_88 = (GLProgramState *)(self);
  local_70 = &local_90;
  uVar3 = (undefined8)cocos2d_EventListenerCustom_create((void *)((lift_string *)frame_a8),(function *)&local_90);
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = uVar3;
  if (&local_90 == local_70) {
    pcVar5 = (code *)(*local_70)[4];
  }
  else {
    if (local_70 == (undefined ***)0x0) goto LAB_00873114;
    pcVar5 = (code *)(*local_70)[5];
  }
  lift_fcall((unsigned long)((unsigned long)pcVar5));
LAB_00873114:
  if (((byte)((unsigned char *)frame_a8)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_a8 + 0x10))));
  }
                    /* try { // try from 00873124 to 00873137 has its CatchHandler @ 008731bc */
  lVar4 = (decltype(lVar4))cocos2d_Director_getInstance();
  cocos2d_EventDispatcher_addEventListenerWithFixedPriority(*(EventDispatcher **)(lVar4 + 0xb0),*(EventListener **)(((unsigned char *)self) + 0xf0),-1);
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_GLProgramState(0x773010UL, (void *)static_cast<void (*)(GLProgramState *)>(&cocos2d_GLProgramState_GLProgramState));
