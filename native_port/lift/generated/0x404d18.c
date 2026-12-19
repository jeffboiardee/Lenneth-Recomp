#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x404d18

/* ss_SS5Manager_getInstance() */

Ref * ss_SS5Manager_getInstance(void)

{
  undefined *puVar1;
  Ref *self;
  
  if ((Ref *)lift_load(&DAT_00c23548, 0, 8) == (Ref *)0x0) {
    self = (Ref *)(lift_new(0x30));
                    /* try { // try from 00404d3c to 00404d3f has its CatchHandler @ 00404d88 */
    cocos2d_Ref_Ref(self);
    puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2ea0, 0, 8);
    *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x28) = 0;
    *(undefined **)self = puVar1 + 0x10;
    *(undefined2 *)(((unsigned char *)self) + 0x2c) = 1;
    cocos2d_Ref_autorelease(self);
    *(uint64_t *)&DAT_00c23548 = (uint64_t)self;
    cocos2d_Ref_retain(self);
  }
  return (Ref *)lift_load(&DAT_00c23548, 0, 8);
}


static lift_fn_register lift_reg_ss_SS5Manager_getInstance(0x304d18UL, (void *)static_cast<Ref * (*)()>(&ss_SS5Manager_getInstance));
