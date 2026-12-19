#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ScissorNode @ 0x4b668c

/* ScissorNode_ScissorNode() */

void __thiscall ScissorNode_ScissorNode(ScissorNode *self)

{
  cocos2d_Node_Node((Node *)self);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc30b0) + 0x10;
                    /* try { // try from 004b66b8 to 004b66bf has its CatchHandler @ 004b66f4 */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x2c0));
                    /* try { // try from 004b66c4 to 004b66c7 has its CatchHandler @ 004b66e4 */
  cocos2d_CustomCommand_CustomCommand((CustomCommand *)(((unsigned char *)self) + 0x310));
  *(undefined8 *)(((unsigned char *)self) + 0x370) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x368) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x360) = 0;
  return;
}


static lift_fn_register lift_reg_ScissorNode_ScissorNode(0x3b668cUL, (void *)static_cast<void (*)(ScissorNode *)>(&ScissorNode_ScissorNode));
