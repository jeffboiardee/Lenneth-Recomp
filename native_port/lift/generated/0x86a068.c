#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x86a068

/* cocos2d_CustomCommand_init(float) */

void __thiscall cocos2d_CustomCommand_init(CustomCommand *self,float param_1)

{
  *(float *)(((unsigned char *)self) + 0xc) = param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_CustomCommand_init(0x76a068UL, (void *)static_cast<void (*)(CustomCommand *, float)>(&cocos2d_CustomCommand_init));
