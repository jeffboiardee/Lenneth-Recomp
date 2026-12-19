#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x8791b8

/* cocos2d_GLProgramStateCache_destroyInstance() */

void cocos2d_GLProgramStateCache_destroyInstance(void)

{
  undefined *puVar1;
  GLProgramStateCache *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc00d8, 0, 8);
  self = (GLProgramStateCache *)(*(GLProgramStateCache **)lift_load(&PTR_s_instance_00bc00d8, 0, 8));
  if (self != (GLProgramStateCache *)0x0) {
    ~GLProgramStateCache(self);
    lift_delete(self);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramStateCache_destroyInstance(0x7791b8UL, (void *)static_cast<void (*)()>(&cocos2d_GLProgramStateCache_destroyInstance));
