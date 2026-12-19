#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeUpdateFromHash @ 0x3b5570

void __thiscall lift_c_cocos2d_Scheduler_removeUpdateFromHash__0x3b5570(Scheduler *self,_listEntry *param_1);
void __thiscall lift_c_cocos2d_Scheduler_removeUpdateFromHash__0x3b5570(Scheduler *self,_listEntry *param_1)

{
  lift_icall((void *)&PTR_removeUpdateFromHash_00bae348, self, param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_Scheduler_removeUpdateFromHash__0x3b5570(0x2b5570UL, reinterpret_cast<void *>(&lift_c_cocos2d_Scheduler_removeUpdateFromHash__0x3b5570));
