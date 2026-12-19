#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// ResourceManager @ 0x403880

/* ss_ResourceManager_ResourceManager() */

void __thiscall ss_ResourceManager_ResourceManager(ResourceManager *self)

{
  undefined *puVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc1bd0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(ResourceManager **)(((unsigned char *)self) + 0x10) = (ResourceManager *)(((unsigned char *)self) + 0x18);
  return;
}


static lift_fn_register lift_reg_ss_ResourceManager_ResourceManager(0x303880UL, (void *)static_cast<void (*)(ResourceManager *)>(&ss_ResourceManager_ResourceManager));
