#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x83b614

/* cocos2d_Director_getInstance() */

Director * cocos2d_Director_getInstance(void)

{
  undefined *puVar1;
  Director *self;
  
  if ((Director *)lift_load(&DAT_00d875d8, 0, 8) == (Director *)0x0) {
    self = (Director *)(lift_new(0x1c0));
    if (self != (Director *)0x0) {
                    /* try { // try from 0083b644 to 0083b64b has its CatchHandler @ 0083b684 */
      cocos2d_Director_Director(self);
      puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc5ad0, 0, 8);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x1b8) = 0x0;
      *(undefined **)self = puVar1 + 0x10;
    }
    *(uint64_t *)&DAT_00d875d8 = (uint64_t)self;
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x10), self);
  }
  return (Director *)lift_load(&DAT_00d875d8, 0, 8);
}


static lift_fn_register lift_reg_cocos2d_Director_getInstance(0x73b614UL, (void *)static_cast<Director * (*)()>(&cocos2d_Director_getInstance));
