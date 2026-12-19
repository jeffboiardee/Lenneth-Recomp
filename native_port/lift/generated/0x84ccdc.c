#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x84ccdc

/* cocos2d_EventListenerTouchOneByOne_create() */

EventListener * cocos2d_EventListenerTouchOneByOne_create(void)

{
  long lVar1;
  undefined *puVar2;
  EventListener *self;
  ulong uVar3;
  code *pcVar4;
  long alStack_70 [4];
  long *local_50;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  self = (EventListener *)(lift_new(0x160));
  if (self == (EventListener *)0x0) goto LAB_0084cdb8;
                    /* try { // try from 0084cd14 to 0084cd1b has its CatchHandler @ 0084ce1c */
  EventListener_EventListener(self);
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc4c50, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x158) = 0x0;
  *(undefined **)self = puVar2 + 0x10;
  local_50 = (long *)0x0;
                    /* try { // try from 0084cd4c to 0084cd67 has its CatchHandler @ 0084cde4 */
  uVar3 = EventListener_init(self,1,lift_load(&PTR_LISTENER_ID_00bc2b70, 0, 8),alStack_70);
  if (alStack_70 == local_50) {
    pcVar4 = (code *)(*(void **)(*local_50 + 0x20));
LAB_0084cd90:
    lift_fcall((unsigned long)((unsigned long)pcVar4));
  }
  else if (local_50 != (long *)0x0) {
    pcVar4 = (code *)(*(void **)(*local_50 + 0x28));
    goto LAB_0084cd90;
  }
  if ((uVar3 & 1) == 0) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
    self = (EventListener *)0x0;
  }
  else {
    cocos2d_Ref_autorelease((Ref *)self);
  }
LAB_0084cdb8:
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_EventListenerTouchOneByOne_create(0x74ccdcUL, (void *)static_cast<EventListener * (*)()>(&cocos2d_EventListenerTouchOneByOne_create));
