#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x404d9c

/* ss_SS5Manager_create() */

Ref * ss_SS5Manager_create(void)

{
  undefined *puVar1;
  Ref *self;
  
  self = (Ref *)(lift_new(0x30));
                    /* try { // try from 00404db4 to 00404db7 has its CatchHandler @ 00404df4 */
  cocos2d_Ref_Ref(self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2ea0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined2 *)(((unsigned char *)self) + 0x2c) = 1;
  cocos2d_Ref_autorelease(self);
  return self;
}


static lift_fn_register lift_reg_ss_SS5Manager_create(0x304d9cUL, (void *)static_cast<Ref * (*)()>(&ss_SS5Manager_create));
