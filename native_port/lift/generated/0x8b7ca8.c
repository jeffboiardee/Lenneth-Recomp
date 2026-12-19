#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// ActionManager @ 0x8b7ca8

/* cocos2d_ActionManager_ActionManager() */

void __thiscall cocos2d_ActionManager_ActionManager(ActionManager *self)

{
  undefined *puVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc13c0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x20) = 0x0;
  *(undefined **)self = puVar1 + 0x10;
  return;
}


static lift_fn_register lift_reg_cocos2d_ActionManager_ActionManager(0x7b7ca8UL, (void *)static_cast<void (*)(ActionManager *)>(&cocos2d_ActionManager_ActionManager));
