#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// QuadCommand @ 0x87a84c

/* cocos2d_QuadCommand_QuadCommand() */

void __thiscall cocos2d_QuadCommand_QuadCommand(QuadCommand *self)

{
  undefined *puVar1;
  
  cocos2d_TrianglesCommand_TrianglesCommand((TrianglesCommand *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2fd8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x94) = 0xffffffff;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_QuadCommand_QuadCommand(0x77a84cUL, (void *)static_cast<void (*)(QuadCommand *)>(&cocos2d_QuadCommand_QuadCommand));
