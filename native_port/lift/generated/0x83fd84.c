#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// Event @ 0x83fd84

/* lift_c_cocos2d_Event_Event(cocos2d::Event::Type) */

void __thiscall cocos2d_Event_Event(Event *self,undefined4 param_2) LIFT_C_LABEL("cocos2d_Event_Event");
/* lift_c_cocos2d_Event_Event(cocos2d::Event::Type) */

void __thiscall cocos2d_Event_Event(Event *self,undefined4 param_2)

{
  undefined *puVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc59c8, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0xc) = param_2;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x10) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined **)self = puVar1 + 0x10;
  return;
}


