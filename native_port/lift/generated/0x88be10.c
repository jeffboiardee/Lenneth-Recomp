#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TrianglesCommand @ 0x88be10

/* cocos2d_TrianglesCommand_TrianglesCommand() */

void __thiscall cocos2d_TrianglesCommand_TrianglesCommand(TrianglesCommand *self)

{
  undefined *puVar1;
  undefined *puVar2;
  
  cocos2d_RenderCommand_RenderCommand((RenderCommand *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc36d0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_DISABLE_00bc48c0, 0, 8);
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = *(undefined8 *)puVar2;
                    /* try { // try from 0088be50 to 0088be53 has its CatchHandler @ 0088be74 */
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0x50));
  *(undefined4 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 7;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_TrianglesCommand_TrianglesCommand(0x78be10UL, (void *)static_cast<void (*)(TrianglesCommand *)>(&cocos2d_TrianglesCommand_TrianglesCommand));
