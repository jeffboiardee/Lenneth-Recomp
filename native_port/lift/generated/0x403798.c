#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x403798

/* ss_ResourceManager_getInstance() */

Ref * ss_ResourceManager_getInstance(void)

{
  undefined *puVar1;
  Ref *self;
  
  if ((Ref *)lift_load(&DAT_00c23540, 0, 8) == (Ref *)0x0) {
    self = (Ref *)(lift_new(0x28));
                    /* try { // try from 004037bc to 004037bf has its CatchHandler @ 00403804 */
    cocos2d_Ref_Ref(self);
    puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc1bd0, 0, 8);
    *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
    *(undefined **)self = puVar1 + 0x10;
    *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
    *(Ref **)(((unsigned char *)self) + 0x10) = (Ref *)(((unsigned char *)self) + 0x18);
    cocos2d_Ref_autorelease(self);
    *(uint64_t *)&DAT_00c23540 = (uint64_t)self;
    cocos2d_Ref_retain(self);
  }
  return (Ref *)lift_load(&DAT_00c23540, 0, 8);
}


static lift_fn_register lift_reg_ss_ResourceManager_getInstance(0x303798UL, (void *)static_cast<Ref * (*)()>(&ss_ResourceManager_getInstance));
