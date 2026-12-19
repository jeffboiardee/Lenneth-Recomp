#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x403818

/* ss_ResourceManager_create() */

Ref * ss_ResourceManager_create(void)

{
  undefined *puVar1;
  Ref *self;
  
  self = (Ref *)(lift_new(0x28));
                    /* try { // try from 00403830 to 00403833 has its CatchHandler @ 0040386c */
  cocos2d_Ref_Ref(self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc1bd0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(Ref **)(((unsigned char *)self) + 0x10) = (Ref *)(((unsigned char *)self) + 0x18);
  cocos2d_Ref_autorelease(self);
  return self;
}


static lift_fn_register lift_reg_ss_ResourceManager_create(0x303818UL, (void *)static_cast<Ref * (*)()>(&ss_ResourceManager_create));
