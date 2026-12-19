#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// RenderCommand @ 0x87aed0

/* cocos2d_RenderCommand_RenderCommand() */

void __thiscall cocos2d_RenderCommand_RenderCommand(RenderCommand *self)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc0460, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x12) = 0x0;
  *(undefined2 *)(((unsigned char *)self) + 0x10) = 1;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x14) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderCommand_RenderCommand(0x77aed0UL, (void *)static_cast<void (*)(RenderCommand *)>(&cocos2d_RenderCommand_RenderCommand));
