#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// printID @ 0x87af50

/* cocos2d_RenderCommand_printID() */

int __thiscall cocos2d_RenderCommand_printID(RenderCommand *self)

{
  int iVar1;
  
  iVar1 = printf("Command Depth: %f\n",(double)*(float *)(((unsigned char *)self) + 0xc));
  return iVar1;
}


static lift_fn_register lift_reg_cocos2d_RenderCommand_printID(0x77af50UL, (void *)static_cast<int (*)(RenderCommand *)>(&cocos2d_RenderCommand_printID));
