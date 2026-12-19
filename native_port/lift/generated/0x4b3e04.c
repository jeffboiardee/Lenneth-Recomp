#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setXywhParOdr @ 0x4b3e04

/* ScrollModule_setXywhParOdr(float, float, float, float, cocos2d::Node*, int) */

void __thiscall
ScrollModule_setXywhParOdr(ScrollModule *self,float param_1,float param_2,float param_3,float param_4,Node *param_5,
          int param_6)

{
  ScrollModule_setCenter(self,param_3 * 0.5 + param_1,param_4 * 0.5 + param_2,param_6,param_3,param_4,param_5);
  return;
}


static lift_fn_register lift_reg_ScrollModule_setXywhParOdr(0x3b3e04UL, (void *)static_cast<void (*)(ScrollModule *, float, float, float, float, Node *, int)>(&ScrollModule_setXywhParOdr));
