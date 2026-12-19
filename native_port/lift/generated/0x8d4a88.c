#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x8d4a88

/* cocos2d_AsyncTaskPool_destroyInstance() */

void cocos2d_AsyncTaskPool_destroyInstance(void)

{
  undefined *puVar1;
  ThreadTasks *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_asyncTaskPool_00bc25c0, 0, 8);
  self = (ThreadTasks *)(*(ThreadTasks **)lift_load(&PTR_s_asyncTaskPool_00bc25c0, 0, 8));
  if (self != (ThreadTasks *)0x0) {
    ThreadTasks_dtor((ThreadTasks *)(((unsigned char *)self) + 400));
    ThreadTasks_dtor((ThreadTasks *)(((unsigned char *)self) + 200));
    ThreadTasks_dtor(self);
    lift_delete(self);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_AsyncTaskPool_destroyInstance(0x7d4a88UL, (void *)static_cast<void (*)()>(&cocos2d_AsyncTaskPool_destroyInstance));
