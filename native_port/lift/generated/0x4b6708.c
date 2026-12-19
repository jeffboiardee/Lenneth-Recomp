#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ScissorNode @ 0x4b6708

/* ScissorNode_dtor() */

void __thiscall ScissorNode_dtor(ScissorNode *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc30b0) + 0x10;
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x310));
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x2c0));
  cocos2d_Node_dtor((Node *)self);
  return;
}


static lift_fn_register lift_reg_ScissorNode_dtor(0x3b6708UL, (void *)static_cast<void (*)(ScissorNode *)>(&ScissorNode_dtor));
