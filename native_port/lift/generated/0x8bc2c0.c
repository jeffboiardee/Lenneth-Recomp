#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AtlasNode @ 0x8bc2c0

/* cocos2d_AtlasNode_AtlasNode() */

void __thiscall cocos2d_AtlasNode_AtlasNode(AtlasNode *self)

{
  undefined *puVar1;
  
  cocos2d_Node_Node((Node *)self);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc1af0) + 0x560;
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1af0) + 0x10;
  *(undefined **)(((unsigned char *)self) + 0x2c0) = puVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x2d0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2c8) = 0;
                    /* try { // try from 008bc2fc to 008bc31b has its CatchHandler @ 008bc334 */
  cocos2d_Color3B_Color3B((Color3B *)(((unsigned char *)self) + 0x2d8));
  *(undefined8 *)(((unsigned char *)self) + 0x2e0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2e8) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x2f8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x300) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x304) = 0x0;
  cocos2d_QuadCommand_QuadCommand((QuadCommand *)(((unsigned char *)self) + 0x308));
  *(undefined8 *)(((unsigned char *)self) + 0x2ec) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_AtlasNode_AtlasNode(0x7bc2c0UL, (void *)static_cast<void (*)(AtlasNode *)>(&cocos2d_AtlasNode_AtlasNode));
