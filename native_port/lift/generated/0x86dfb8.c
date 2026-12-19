#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x86dfb8

/* cocos2d_GLProgramCache_getInstance() */

Ref * cocos2d_GLProgramCache_getInstance(void)

{
  undefined *puVar1;
  Ref *self;
  
  if ((Ref *)lift_load(&DAT_00d89f18, 0, 8) == (Ref *)0x0) {
    self = (Ref *)(lift_new(0x38));
    if (self != (Ref *)0x0) {
                    /* try { // try from 0086dfe8 to 0086dfef has its CatchHandler @ 0086e02c */
      cocos2d_Ref_Ref(self);
      puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2210, 0, 8);
      *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
      *(undefined **)self = puVar1 + 0x10;
      *(undefined4 *)(((unsigned char *)self) + 0x30) = 0x3f800000;
    }
    *(uint64_t *)&DAT_00d89f18 = (uint64_t)self;
    cocos2d_GLProgramCache_init((GLProgramCache *)self);
  }
  return (Ref *)lift_load(&DAT_00d89f18, 0, 8);
}


static lift_fn_register lift_reg_cocos2d_GLProgramCache_getInstance(0x76dfb8UL, (void *)static_cast<Ref * (*)()>(&cocos2d_GLProgramCache_getInstance));
