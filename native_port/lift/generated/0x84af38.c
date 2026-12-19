#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~EventListenerCustom @ 0x84af38

/* cocos2d_EventListenerCustom_dtor() */

void __thiscall cocos2d_EventListenerCustom_dtor(EventListenerCustom *self)

{
  EventListenerCustom *pEVar1;
  code *pcVar2;
  
  pEVar1 = (EventListenerCustom *)(*(EventListenerCustom **)(((unsigned char *)self) + 0xa0));
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc20c8) + 0x10;
  if ((void *)(((unsigned char *)self) + 0x80) == (void *)pEVar1) {
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pEVar1) + 0x20));
  }
  else {
    if (pEVar1 == (EventListenerCustom *)0x0) goto LAB_0084af84;
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pEVar1) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar2));
LAB_0084af84:
  cocos2d_EventListener_dtor((EventListener *)self);
  lift_delete(self);
  return;
}


