#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x84b970

/* cocos2d_EventListenerKeyboard_create() */

EventListener * cocos2d_EventListenerKeyboard_create(void)

{
  undefined *puVar1;
  long lVar2;
  EventListener *self;
  ulong uVar3;
  code *pcVar4;
  undefined **local_70;
  EventListener *pEStack_68;
  long *local_50;
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  self = (EventListener *)(lift_new(0xe0));
  if (self == (EventListener *)0x0) goto LAB_0084ba44;
                    /* try { // try from 0084b9a8 to 0084b9af has its CatchHandler @ 0084baa8 */
  EventListener_EventListener(self);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc5a90) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  local_70 = (undefined **)&PTR_LAB_00b9abc8;
  *(undefined **)self = puVar1;
  pEStack_68 = (EventListener *)(self);
  local_50 = (long *)&local_70;
                    /* try { // try from 0084b9dc to 0084b9f3 has its CatchHandler @ 0084ba70 */
  uVar3 = EventListener_init(self,3,lift_load(&PTR_LISTENER_ID_00bc3fc8, 0, 8),&local_70);
  if (&local_70 == (undefined ***)local_50) {
    pcVar4 = (code *)(*(void **)(*local_50 + 0x20));
LAB_0084ba1c:
    lift_fcall((unsigned long)((unsigned long)pcVar4));
  }
  else if (local_50 != (long *)0x0) {
    pcVar4 = (code *)(*(void **)(*local_50 + 0x28));
    goto LAB_0084ba1c;
  }
  if ((uVar3 & 1) == 0) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
    self = (EventListener *)0x0;
  }
  else {
    cocos2d_Ref_autorelease((Ref *)self);
  }
LAB_0084ba44:
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_EventListenerKeyboard_create(0x74b970UL, (void *)static_cast<EventListener * (*)()>(&cocos2d_EventListenerKeyboard_create));
