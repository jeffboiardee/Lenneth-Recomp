#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// EventListener @ 0x8d5ce4

/* cocos2d_EventListener_EventListener() */

void __thiscall cocos2d_EventListener_EventListener(EventListener *self)

{
  undefined *puVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc3eb8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x60) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 100) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x6a) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_EventListener_EventListener(0x7d5ce4UL, (void *)static_cast<void (*)(EventListener *)>(&cocos2d_EventListener_EventListener));
