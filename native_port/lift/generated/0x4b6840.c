#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTargetOffsetNode @ 0x4b6840

/* ScissorNode_setTargetOffsetNode(cocos2d::Node*) */

void __thiscall ScissorNode_setTargetOffsetNode(ScissorNode *self,Node *param_1)

{
  undefined4 uVar1;
  
  uVar1 = lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0xd0), param_1);
  *(undefined4 *)(((unsigned char *)self) + 0x370) = uVar1;
  uVar1 = lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0xe0), param_1);
  *(undefined4 *)(((unsigned char *)self) + 0x374) = uVar1;
  return;
}


static lift_fn_register lift_reg_ScissorNode_setTargetOffsetNode(0x3b6840UL, (void *)static_cast<void (*)(ScissorNode *, Node *)>(&ScissorNode_setTargetOffsetNode));
