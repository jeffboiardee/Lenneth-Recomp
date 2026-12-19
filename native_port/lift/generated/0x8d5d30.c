#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~EventListener @ 0x8d5d30

/* cocos2d_EventListener_dtor() */

void __thiscall cocos2d_EventListener_dtor(EventListener *self)

{
  EventListener *pEVar1;
  code *pcVar2;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3eb8) + 0x10;
  if ((((unsigned char *)self)[0x48] & 1) != 0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x58));
  }
  pEVar1 = (EventListener *)(*(EventListener **)(((unsigned char *)self) + 0x30));
  if ((void *)(((unsigned char *)self) + 0x10) == (void *)pEVar1) {
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pEVar1) + 0x20));
  }
  else {
    if (pEVar1 == (EventListener *)0x0) goto LAB_008d5d8c;
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pEVar1) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar2));
LAB_008d5d8c:
  cocos2d_Ref_dtor((Ref *)self);
  return;
}

static lift_fn_register lift_reg_cocos2d_EventListener_dtor_7d5d30(0x7d5d30UL, (void *)static_cast<void (*)(EventListener *)>(&cocos2d_EventListener_dtor));
