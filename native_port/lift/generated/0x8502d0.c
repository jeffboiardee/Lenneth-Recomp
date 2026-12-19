#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleAll @ 0x8502d0

/* cocos2d_Scheduler_unscheduleAll() */

void __thiscall cocos2d_Scheduler_unscheduleAll(Scheduler *self)

{
  cocos2d_Scheduler_unscheduleAllWithMinPriority(self,-0x80000000);
  return;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_unscheduleAll(0x7502d0UL, (void *)static_cast<void (*)(Scheduler *)>(&cocos2d_Scheduler_unscheduleAll));
