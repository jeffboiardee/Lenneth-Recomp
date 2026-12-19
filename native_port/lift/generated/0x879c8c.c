#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// GroupCommandManager @ 0x879c8c

/* cocos2d_GroupCommandManager_GroupCommandManager() */

void __thiscall cocos2d_GroupCommandManager_GroupCommandManager(GroupCommandManager *self)

{
  undefined *puVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc39c8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x30) = 0x3f800000;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_GroupCommandManager_GroupCommandManager(0x779c8cUL, (void *)static_cast<void (*)(GroupCommandManager *)>(&cocos2d_GroupCommandManager_GroupCommandManager));
