#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reorderChild @ 0x815d40

/* cocos2d_Sprite_reorderChild(cocos2d::Node*, int) */

void __thiscall cocos2d_Sprite_reorderChild(Sprite *self,Node *param_1,int param_2)

{
  if ((*(long *)(((unsigned char *)self) + 0x2d8) != 0) && (((unsigned char *)self)[0x1e3] == (unsigned char)0x0)) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x608), self);
    cocos2d_SpriteBatchNode_reorderBatch(*(SpriteBatchNode **)(((unsigned char *)self) + 0x2d8),true);
  }
  cocos2d_Node_reorderChild((Node *)self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_reorderChild(0x715d40UL, (void *)static_cast<void (*)(Sprite *, Node *, int)>(&cocos2d_Sprite_reorderChild));
